#!/usr/bin/env python3
"""Compile probe.c with every ProDG version / flag set and compare against the original asm.

Usage: python3 tools/prodg_probe/probe.py [cc1 flags...]
  ONLY=3.8.1 tries one version. VERBOSE=1 prints both instruction lists where they differ.
Relocated operands are ignored, so only instruction choice, registers and scheduling count.
"""
import os, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import decomp

OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
WIBO = ROOT / "build/tools/wibo"
PRODG = ROOT / "build/compilers/ProDG"
SRC = Path(__file__).with_name("probe.c")


def target_funcs():
    """The original instructions of every function probe.c defines."""
    names = re.findall(r"^[\w *]*?\b(\w+)\([^;{]*\)\s*\{", SRC.read_text(), re.M)
    return {name: [ins for ins, _ in decomp.original(name)] for name in names}


def built_funcs(obj: Path):
    dis = subprocess.run([OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout
    funcs, cur, pending = {}, None, None
    for line in dis.splitlines():
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            cur = funcs.setdefault(m.group(1), [])
        elif m := re.match(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line):
            cur.append([m.group(1).split("#")[0].split("<")[0], False])
        elif "R_PPC" in line and cur:
            cur[-1][1] = True
    return {k: [decomp.norm(i, r) for i, r in v] for k, v in funcs.items()}


# Macros ngccc passes to cpp (from `ngccc -v`). The driver itself crashes under wibo for
# 3.5-3.7, so run cpp -> cc1 -> GNU as ourselves; ngccc only adds the -O level to cc1.
CPP_DEFS = (
    "-D__GNUC__=2 -D__GNUC_MINOR__=95 -D__NOASMPP__ -DPPC -D__PPC__ -D__PPC -Acpu(powerpc) "
    "-Amachine(powerpc) -D__CHAR_UNSIGNED__ -D_BIG_ENDIAN -D__BIG_ENDIAN__ -Amachine(bigendian) "
    "-D__PTRDIFF_TYPE__=int -D__SIZE_TYPE__=unsigned -D_CALL_SYSV -DSN_TARGET_NGC -D__SN__ "
    "-D_LANGUAGE_C -D__LANGUAGE_C -DLANGUAGE_C"
).split()
AS = ROOT / "build/binutils/powerpc-eabi-as"


def compile_obj(cdir: Path, flags, td: Path, obj: Path):
    cpp = next(p for p in cdir.iterdir() if p.name.lower() == "cpp.exe")
    pre, asm = td / "probe.i", td / "probe.s"
    defs = CPP_DEFS + (["-D__OPTIMIZE__"] if any(f.startswith("-O") and f != "-O0" for f in flags) else [])
    steps = [
        [WIBO, cpp, *defs, SRC, pre],
        [WIBO, cdir / "cc1.exe", *flags, "-quiet", pre, "-o", asm],
        [AS, "-mgekko", asm, "-o", obj],
    ]
    for cmd in steps:
        r = decomp.run_compiler(cmd, cwd=td)
        if r.returncode:
            return r
    return r


def main():
    targets = target_funcs()
    flagsets = [["-O2"], ["-O3"], ["-O2", "-mps-float"]] if len(sys.argv) < 2 else [sys.argv[1:]]
    versions = [os.environ["ONLY"]] if os.environ.get("ONLY") else sorted(p.name for p in PRODG.iterdir())
    for ver in versions:
        if ver.endswith("-libm"):  # not SN's: the build makes it from 3.8.1, see tools/prodg_libm.py
            continue
        cdir = PRODG / ver
        for flags in flagsets:
            with tempfile.TemporaryDirectory() as td:
                obj = Path(td) / "probe.o"
                r = compile_obj(cdir, flags, Path(td), obj)
                if not obj.exists():
                    print(f"{ver:8} {' '.join(flags):18} compile failed: {(r.stdout + r.stderr).strip()[:150]}")
                    continue
                res = []
                for name, ins in built_funcs(obj).items():
                    tgt = targets.get(name)
                    ok = tgt == ins
                    res.append(f"{name}:{'OK' if ok else 'diff'}")
                    if not ok and os.environ.get("VERBOSE"):
                        print(f"    {name} built/target:")
                        for a, b in zip(ins + [""] * 40, (tgt or []) + [""] * 40):
                            if a or b:
                                print(f"      {'  ' if a == b else '!!'} {a:32} {b}")
                print(f"{ver:8} {' '.join(flags):18} " + "  ".join(res))


if __name__ == "__main__":
    main()
