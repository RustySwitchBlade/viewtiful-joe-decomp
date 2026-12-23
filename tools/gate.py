#!/usr/bin/env python3
"""Every check a change has to pass: configure, build, main.dol hash, unit audit, strict check of all linked functions.

  python3 tools/gate.py [DIR]     run them on the checkout DIR (default: this one) and stop at the first that fails

It commits nothing. tools/landing and tools/benchmark use it, and with it `run` (a command with limits on memory and
time) and `uses_assembly`. Linux only. VJ_JOBS sets ninja's -j (default 6).
"""
import hashlib
import os
import re
import shlex
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from game import VERSION

JOBS = int(os.environ.get("VJ_JOBS", 6))
MEMORY_KB = 6_000_000  # address space per process; a bad address range can make a tool ask for all of the memory
# Now and then a compiler under wibo goes to sleep for good (see COMPILE_TIMEOUT in decomp.py). A normal compile takes
# under two seconds.
FROZEN = 60          # seconds without using the CPU, after which it is killed and the command run again
COMPILE_LIMIT = 300  # seconds after which any compile is killed, and not tried again
PYTHON = shlex.quote(sys.executable)


def session(sid):
    """{pid: (state, parent, age in seconds, CPU seconds, program)} of the processes in a session and all they started:
    decomp.py gives each compiler a session of its own."""
    uptime = float(Path("/proc/uptime").read_text().split()[0])
    hz = os.sysconf("SC_CLK_TCK")
    found, others = {}, {}
    for entry in Path("/proc").iterdir():
        if not entry.name.isdigit():
            continue
        try:
            f = (entry / "stat").read_text().rsplit(")", 1)[1].split()
            program = (entry / "cmdline").read_bytes().split(b"\0")[0].decode(errors="replace")
        except OSError:
            continue
        if f[0] != "Z":
            (found if int(f[3]) == sid else others)[int(entry.name)] = (
                f[0], int(f[1]), uptime - int(f[19]) / hz, (int(f[11]) + int(f[12])) / hz, program)
    while started := {pid: others.pop(pid) for pid in list(others) if others[pid][1] in found}:
        found.update(started)
    return found


def kill(pid):
    try:
        os.kill(pid, signal.SIGKILL)
    except ProcessLookupError:
        pass


def stop(p):
    """End a command and all it started. SIGINT first: ninja then removes the outputs it had half written."""
    if p.poll() is None:
        os.killpg(p.pid, signal.SIGINT)
        try:
            p.wait(10)
        except subprocess.TimeoutExpired:
            pass
    for pid in session(p.pid):
        kill(pid)
    p.wait()


def run(command, cwd, limit=1800, tries=4):
    """(exit code, output) of a shell command. After `limit` seconds it is stopped, with exit code 124."""
    for _ in range(tries):
        frozen, note = False, ""
        with tempfile.TemporaryFile() as log:
            p = subprocess.Popen(["/bin/bash", "-c", f"ulimit -v {MEMORY_KB}; {command}"], cwd=cwd,
                                 stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                                 start_new_session=True, env={**os.environ, "NO_COLOR": "1"})
            end = time.monotonic() + limit
            try:
                while True:
                    try:
                        p.wait(5)
                        break
                    except subprocess.TimeoutExpired:
                        pass
                    if time.monotonic() > end:
                        stop(p)
                        note = f"\n[stopped after {limit} s]"
                        break
                    procs = session(p.pid)
                    parents = {v[1] for v in procs.values()}
                    for pid, (_, _, age, cpu, program) in procs.items():
                        if not re.search(r"(^|/)wibo(\.real)?$", program):
                            continue
                        if age > COMPILE_LIMIT:
                            note = f"\n[killed a compiler after {COMPILE_LIMIT} s]"
                            kill(pid)
                        elif age > FROZEN and cpu < 0.5 and pid not in parents:
                            frozen = True
                            kill(pid)
            except BaseException:
                stop(p)
                raise
            log.seek(0)
            text = log.read().decode(errors="replace")
        if note:
            return 124, text + note
        if not frozen:
            break
    return p.returncode, text


def expected(root):
    """The SHA-1 that main.dol must have."""
    return (Path(root) / f"config/{VERSION}/build.sha1").read_text().split()[0]


def checks(root):
    """(name, passed, text) of one check after the other."""
    root = Path(root)
    code, text = run(f"{PYTHON} configure.py", root)
    yield "configure", code == 0, text
    code, text = run(f"ninja -j{JOBS}", root)
    yield "build", code == 0, "\n".join(l for l in text.splitlines() if not re.match(r"\[\d+/\d+\]", l) and not re.search(r" (WARN|INFO) ", l))
    # Not proof on its own: after a failed build the last good main.dol is still there.
    dol = root / f"build/{VERSION}/main.dol"
    sha1 = hashlib.sha1(dol.read_bytes()).hexdigest() if dol.exists() else "missing"
    yield "main.dol hash", sha1 == expected(root), f"main.dol sha1 {sha1}, want {expected(root)}"
    code, text = run(f"{PYTHON} tools/audit_units.py", root)
    yield "unit audit", code == 0, text
    code, text = run(f"{PYTHON} tools/strict_check.py --linked", root)
    yield "strict check of the linked functions", code == 0, text


def verify(root, only_build=False):
    """(passed, text): text is the strict check's summary, or what the first failing check said."""
    for name, passed, text in checks(root):
        if not passed:
            return False, f"{name} failed:\n{text.strip()[-3500:]}"
        if only_build and name == "main.dol hash":
            return True, "main.dol: OK"
    return True, f"main.dol: OK; {text.strip().splitlines()[-1]}"


# Instructions without operands: `asm("sync")` after an `if (x)` is one of these, not a name for a declaration.
BARE_INSTRUCTIONS = {"nop", "sync", "isync", "eieio", "blr", "blrl", "bctr", "bctrl", "sc", "rfi", "tlbsync", "trap"}


def uses_assembly(source):
    """True when C source has assembly instructions.

    Not assembly: a register pin or symbol name on a declaration, and an asm statement with an empty template
    (`__asm__ volatile("" ::: "memory");`), which emits nothing and only steers the optimiser.
    """
    code = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"', lambda m: m[0] if m[0][0] == '"' else " ", source, flags=re.S)
    code = re.sub(r'(?<=[\w\]\)])\s*\b(?:__asm__|__asm|asm)\s*\(\s*"([\w.$]+)"\s*\)',
                  lambda m: m[0] if m[1] in BARE_INSTRUCTIONS else "", code)
    for m in re.finditer(r"\b(?:__asm__|__asm|asm)\b\s*(?:(?:__volatile__|volatile)\s*)?", code):
        template = re.match(r'\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)', code[m.end():])
        if not template or "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', template[1])).strip():
            return True
    return False


def main():
    if len(sys.argv) > 2 or sys.argv[1:2] in (["-h"], ["--help"]):
        sys.exit(__doc__)
    passed, text = verify(sys.argv[1] if len(sys.argv) == 2 else Path(__file__).resolve().parents[1])
    print(text)
    sys.exit(0 if passed else 1)


if __name__ == "__main__":
    main()
