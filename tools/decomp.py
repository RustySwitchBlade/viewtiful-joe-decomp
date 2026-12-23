#!/usr/bin/env python3
"""One-command workflow for decompiling a game function.

  python3 tools/decomp.py draft FN              m2c first draft, using include/ as context
  python3 tools/decomp.py check FN FILE.c       compile with ProDG, compare FN to the original
  python3 tools/decomp.py add FN FILE.c [--commit]
                                                give FN its own unit (src/game/FN.c) and link it
                                                via tools/promote_unit.py (kept only if main.dol
                                                still matches; --commit also commits it to git)

FN may already be linked, except for `add`: `check` works on any finished game function.
Requires a prior `ninja` run (asm in build/GVJE08/asm, tools in build/) and m2c cloned to
build/tools/m2c.
"""
import ast
import contextlib
import fcntl
import functools
import itertools
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

import game

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
PRODG = BUILD / "compilers" / game.GAME_COMPILER
OBJDUMP = BUILD / "binutils/powerpc-eabi-objdump"
M2C = BUILD / "tools/m2c/m2c.py"
CFLAGS = ["-O2", "-I", str(ROOT / "include"), "-I", str(game.BUILT / "include")]
# Headers m2c gets as context (preprocessed with the host cpp)
CONTEXT_HEADERS = ["types.h", "game.h", "dolphin_vi.h"]


@contextlib.contextmanager
def build_lock():
    """Sessions share this checkout, so only one at a time may change the config and build."""
    with open(BUILD / "build.lock", "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        yield


def require_clean_config():
    """Before a landing that will be committed: units that something else left in the config, a killed
    run for example, would go into the commit without their sources."""
    dirty = subprocess.run(["git", "status", "--porcelain", game.SPLITS, game.SYMBOLS, game.CONFIGURE], cwd=ROOT,
                           capture_output=True, text=True).stdout
    if dirty.strip():
        sys.exit("The config files have uncommitted changes. Commit or restore them first, or leave out --commit:\n" + dirty)


def function_name(path) -> str:
    """The function a draft is for: fn_80012345_v2.c and fn_80012345.c are both for fn_80012345."""
    name = Path(path).name.split(".")[0]
    m = re.search(r"fn_[0-9A-F]{8}", name)
    return m.group(0) if m else re.sub(r"_v\d+$", "", name)


def asm_files(fn: str):
    """The files that may hold fn's original assembly: first the one that should, then all others."""
    import strict_check  # it imports this module
    asm = game.BUILT / "asm"
    likely = []
    if entry := strict_check.symbols().by_name.get(fn):
        section, address, _ = entry
        if unit := strict_check.unit_at(section, address):
            likely = [asm / Path(unit).with_suffix(".s")]
        else:  # a range without a unit has a file named after its start; files of older configurations stay
            starts = {int(p.name.split("_")[2], 16): p for p in asm.glob(f"auto_*_{section[1:]}.s")}
            likely = [starts[start] for start in sorted(starts, reverse=True) if start <= address]
    return itertools.chain((p for p in likely if p.exists()), asm.rglob("*.s"))


def function_asm(fn: str) -> str:
    """The original assembly of fn, linked or not."""
    for path in asm_files(fn):
        m = re.search(rf"^\.fn {re.escape(fn)},.*?^\.endfn {re.escape(fn)}$", path.read_text(), re.S | re.M)
        if m:
            return m.group(0) + "\n"
    sys.exit(f"{fn}: not found in build/{game.VERSION}/asm (run ninja first)")


@functools.cache
def toolchain(fn: str):
    """(compiler folder, extra flags) for fn: PRODG and none, except in units that configure.py gives
    their own, like those of the math library."""
    import strict_check
    entry = strict_check.symbols().by_name.get(fn)
    unit = entry and strict_check.unit_at(*entry[:2])
    line = unit and re.search(rf'Object\(\w+, "{re.escape(unit)}".*', game.CONFIGURE.read_text())
    if not line or not unit.startswith(f"{game.GAME_UNITS}/"):
        return PRODG, []
    version = re.search(r'mw_version="([^"]+)"', line.group())
    flags = re.search(r"extra_cflags=(\[[^\]]*\])", line.group())
    return BUILD / "compilers" / version.group(1) if version else PRODG, ast.literal_eval(flags.group(1)) if flags else []


def require_m2c():
    if not M2C.exists():
        sys.exit("m2c is missing: git clone https://github.com/matt-kempster/m2c build/tools/m2c")


def draft(fn: str) -> None:
    require_m2c()
    with tempfile.TemporaryDirectory() as td:
        asm = Path(td) / f"{fn}.s"
        asm.write_text(function_asm(fn))
        ctx = Path(td) / "ctx.c"
        src = "".join(f'#include "{h}"\n' for h in CONTEXT_HEADERS)
        r = subprocess.run(["cpp", "-P", "-I", str(ROOT / "include"), "-"], input=src,
                           capture_output=True, text=True)
        ctx.write_text(r.stdout)
        r = subprocess.run([sys.executable, M2C, "-t", "ppc-gcc-c", "--context", ctx, asm],
                           capture_output=True, text=True)
        print(r.stdout + r.stderr, end="")


def norm(ins: str, reloc: bool) -> str:
    """Comparable form of an instruction: numbers as decimal, relocated operands dropped."""
    ins = re.sub(r"\s+", " ", ins.strip())
    # Floating comparisons call the fourth CR bit 'un'; integer aliases call it 'so'.
    if ins.startswith("cr"):
        ins = re.sub(r"\bun\b", "so", ins)
        ins = re.sub(r"cr(\d)un\b", r"cr\1so", ins)
        ins = re.sub(r"4\*cr(\d)\+un\b", r"cr\1so", ins)
    ins = re.sub(r"4\*cr(\d)\+(lt|gt|eq|so)", r"cr\1\2", ins)  # objdump vs dtk CR bit names
    op, _, args = ins.partition(" ")
    args = args.replace(" ", "")
    if op in ("extrwi", "extrwi."):
        dest, src, width, begin = args.split(",")
        width, begin = int(width, 0), int(begin, 0)
        op = "rlwinm." if op.endswith(".") else "rlwinm"
        args = f"{dest},{src},{(begin + width) % 32},{32 - width},31"
    if op == "clrlslwi":
        dest, src, b, n = args.split(",")
        b, n = int(b, 0), int(n, 0)
        op = "rlwinm"
        args = f"{dest},{src},{n},{b - n},{31 - n}"
    if op in ("subi", "subis", "subic", "subic."):
        # dtk prints subtract-immediate aliases; objdump prints add with a negative immediate.
        op = {"subi": "addi", "subis": "addis", "subic": "addic", "subic.": "addic."}[op]
        args = re.sub(r",(-?)(0x[0-9a-fA-F]+|\d+)$", lambda m: "," + ("" if m.group(1) else "-") + m.group(2), args)
    args = re.sub(r"(?<![\w.])-?(?:0x[0-9a-fA-F]+|\d+)\b", lambda m: str(int(m.group(0), 0)), args)
    if op in ("lis", "addis", "ori", "oris", "xori", "xoris", "andi.", "andis."):
        # objdump prints these 16-bit immediates signed, dtk unsigned
        args = re.sub(r"(-?\d+)$", lambda m: str(int(m.group(1)) & 0xFFFF), args)
    direct_branch = op.startswith("b") and not op.endswith(("lr", "ctr", "lrl", "ctrl"))
    if direct_branch:
        args = re.sub(r"[^,]*$", "", args)  # branch targets
    if reloc and not direct_branch:
        args = args.split(",")[0]
    return f"{op} {args}"


def original(fn: str, asm: str = None):
    """[(comparable form, text)] of the original's instructions; asm is fn's assembly if it was read already."""
    out = []
    for line in (asm or function_asm(fn)).splitlines():
        if line.startswith("/*"):
            ins = line.split("*/", 1)[1]
            out.append((norm(ins, "@" in ins), ins.strip()))
    return out


# A compiler under wibo now and then goes to sleep for good (11 of 859,028 logged
# starts by 2026-12-05). A normal compile takes under two seconds.
# Past this limit it is ended and started once more, because the source has nothing to do with it.
# If that doesn't help either, the call stops with an error instead of waiting forever.
COMPILE_TIMEOUT = 300


class CompilerHung(BaseException):
    """A compiler gave no result within COMPILE_TIMEOUT seconds, twice.

    Not an Exception on purpose: callers that treat "doesn't compile" as an ordinary outcome
    (`except Exception`, `except SystemExit`) must not take a hang for one.
    """


def run_compiler(command, **options):
    """subprocess.run for a program under wibo, with its output captured and the time limit above."""
    for _ in range(2):
        with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace",
                              start_new_session=True, **options) as process:
            try:
                out, err = process.communicate(timeout=COMPILE_TIMEOUT)
                return subprocess.CompletedProcess(command, process.returncode, out, err)
            except BaseException as error:
                with contextlib.suppress(ProcessLookupError):
                    os.killpg(process.pid, signal.SIGKILL)  # the driver runs cpp and cc1 as processes of their own
                if not isinstance(error, subprocess.TimeoutExpired):
                    raise
    raise CompilerHung(f"the compiler gave no result after {COMPILE_TIMEOUT} s, twice: {' '.join(map(str, command))}")


def compile_source(src, obj, fn: str = None):
    """Compile src with ProDG's driver, using the flags of fn's unit. If it doesn't compile there is no obj."""
    prodg, extra = toolchain(fn) if fn else (PRODG, [])
    folder = Path(obj).parent  # a temporary one: the driver leaves .i and .s files behind if it's killed
    # Its names for those are not unique, so compiles at the same time can't share a folder, as they would with TMPDIR set.
    return run_compiler([BUILD / "tools/wibo", prodg / "ngccc.exe", *CFLAGS, *extra, "-c", Path(src).resolve(), "-o", obj],
                        cwd=folder, env={**os.environ, "SN_NGC_PATH": str(prodg), "TMPDIR": str(folder)})


def compiled(fn: str, src: Path):
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        r = compile_source(src, obj, fn)
        if not obj.exists():
            sys.exit(f"compile failed:\n{r.stdout}{r.stderr}")
        dis = subprocess.run([OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout
    out, cur = [], False
    for line in dis.splitlines():
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            cur = m.group(1) == fn
        elif cur and (m := re.match(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)):
            out.append([m.group(1).split("#")[0].split("<")[0].strip(), False])
        elif cur and "R_PPC" in line and out:
            out[-1][1] = True
    return [(norm(i, r), i) for i, r in out]


def check(fn: str, src: Path) -> bool:
    want, got = original(fn), compiled(fn, src)
    if not got:
        sys.exit(f"{fn} not found in compiled {src}")
    same = 0
    for k in range(max(len(want), len(got))):
        w = want[k] if k < len(want) else ("", "")
        g = got[k] if k < len(got) else ("", "")
        ok = w[0] == g[0]
        same += ok
        print(f"{'  ' if ok else '!!'} {g[1]:<36} {w[1]}")
    # The text comparison above can't see relocated operands or branch targets, and a mistake in norm
    # can make correct code look different. The strict check compares real words, so it decides.
    import strict_check
    result = strict_check.verify_source(fn, src)
    if not result.ok and not same == len(want) == len(got):
        print(f"\n{fn}: {same}/{max(len(want), len(got))} instructions match")
        return False
    if not result.ok:
        print(f"\n{fn}: instructions match, but these don't (see tools/strict_check.py):")
        for problem in result.problems:
            print(f"  {problem}")
        return False
    print(f"\n{fn}: MATCH")
    for name, (start, end) in result.placement.items():
        print(f"  {name} goes at {start:08X}..{end:08X}")
    for name, value in result.section_align.items():
        print(f"  needs section_align={{\"{name}\": {value}}}")
    return True


def add(fn: str, src: Path, commit: bool) -> None:
    import promote_unit
    import strict_check
    if commit:
        require_clean_config()
    entry = strict_check.symbols().by_name.get(fn)
    if entry is None:
        sys.exit(f"{fn} is not in symbols.txt")
    _, start, size = entry
    if taken := strict_check.unit_at(".text", start):
        sys.exit(f"{fn} already has a unit, {taken}. If it isn't linked, put the source there and mark it Matching in configure.py")
    if not check(fn, src):
        sys.exit("not adding: function doesn't match yet")
    sys.stdout.flush()
    unit = f"{game.GAME_UNITS}/{fn}"
    dst = ROOT / "src" / f"{unit}.c"
    copied = src.resolve() != dst.resolve()
    # splits.txt: insert the unit in address order
    splits, cfg = game.SPLITS, game.CONFIGURE
    before = {splits: splits.read_text(), cfg: cfg.read_text()}
    head, _, rest = before[splits].partition("\n\n")
    blocks = [b for b in rest.strip().split("\n\n") if b]
    new = f"{unit}.c:\n\t.text       start:0x{start:08X} end:0x{start + size:08X}"
    key = lambda b: int(re.search(r"start:0x([0-9A-F]+)", b).group(1), 16)
    blocks = sorted(blocks + [new], key=key)
    added = False
    try:
        if copied:
            shutil.copy(src, dst)
        splits.write_text(head + "\n\n" + "\n\n".join(blocks) + "\n")
        # configure.py: append to the game library as NonMatching; promote_unit flips it
        line = f'            Object(NonMatching, "{unit}.c"),\n'
        cfg.write_text(before[cfg].replace(game.GAME_ANCHOR, game.GAME_ANCHOR + line, 1))
        subprocess.run(["ninja"], cwd=ROOT, capture_output=True)  # compile it so its data can be placed
        added = subprocess.run([sys.executable, ROOT / "tools/promote_unit.py", unit], cwd=ROOT).returncode == 0
    finally:
        if not added:
            for path, text in before.items():
                path.write_text(text)
            if copied:
                dst.unlink(missing_ok=True)
    if not added:
        subprocess.run(["ninja"], cwd=ROOT, capture_output=True)
        sys.exit(f"{fn} not added; the config files are as they were")
    if commit:
        promote_unit.commit(unit)


def main():
    args = [arg for arg in sys.argv[1:] if arg != "--commit"]
    if len(args) != {"draft": 2, "check": 3, "add": 3}.get(args[0] if args else None):
        sys.exit(__doc__)
    cmd, fn = args[:2]
    if cmd == "draft":
        draft(fn)
    elif cmd == "check":
        sys.exit(0 if check(fn, Path(args[2])) else 1)
    else:
        add(fn, Path(args[2]), "--commit" in sys.argv)


if __name__ == "__main__":
    main()
