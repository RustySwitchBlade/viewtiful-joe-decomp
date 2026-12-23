#!/usr/bin/env python3
"""Compile HVQM4 codec drafts with CodeWarrior and compare them with the original.

  python3 tools/cw_check.py [--diff] [--shape] [--ver 1.3.2] [--flags "..."] FILE.c [FILE.c ...]

--shape ignores register numbers, which shows structural differences on their own: when it's clean, only
types and declaration order are left.

The codec at 0x801EF968..0x801F5554 is Hudson's prebuilt library, built with CodeWarrior rather than
ProDG, so tools/hand_check.py and match_search.py can't judge it. The function name is read from the file
name, so fn_80012345_v2.c and fn_80012345_cw.c both test fn_80012345. This compares instructions only: relocated
operands and branch targets are ignored, so tools/land_codec.py's build and hash check is the real proof.
"""
import difflib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import decomp
import game

ROOT = Path(__file__).resolve().parents[1]
VERSION = Path(game.CODEC_COMPILER).name
FLAGS = ("-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto "
         "-nosyspath -RTTI off -fp_contract off -str reuse -multibyte -maxerrors 1 -W off -sdata 0 -sdata2 0").split()


def disassemble(source, version=VERSION, extra=()):
    """The compiled object's disassembly, or (None, compiler output) if it didn't compile."""
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="vjcw") as td:
        obj = Path(td) / "out.o"
        command = [ROOT / "build/tools/wibo", ROOT / f"build/compilers/GC/{version}/mwcceppc.exe", *FLAGS, *extra,
                   "-i", ROOT / "include", "-i", game.BUILT / "include", "-c", Path(source).resolve(), "-o", obj]
        result = decomp.run_compiler(command, cwd=td)
        if not obj.exists():
            return None, (result.stdout + result.stderr)[-800:]
        return subprocess.run([decomp.OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout, None


def instructions(listing, fn):
    found, current = [], False
    for line in listing.splitlines():
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            current = m.group(1) == fn
        elif current and (m := re.match(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)):
            found.append([m.group(1).split("#")[0].split("<")[0].strip(), False])
        elif current and "R_PPC" in line and found:
            found[-1][1] = True
    return [decomp.norm(text, relocated) for text, relocated in found]


def compare(path, version=VERSION, extra=(), show_diff=False, shape=False):
    """True if the instructions match."""
    fn = decomp.function_name(path)
    listing, error = disassemble(path, version, extra)
    if listing is None:
        print(fn, "doesn't compile:\n", error)
        return False
    want = [normal for normal, _ in decomp.original(fn)]
    got = instructions(listing, fn)
    if shape:
        want = [re.sub(r"\b[rf]\d+\b", "R", item) for item in want]
        got = [re.sub(r"\b[rf]\d+\b", "R", item) for item in got]
    matcher = difflib.SequenceMatcher(None, want, got, autojunk=False)
    same = want == got
    print(fn, "MATCH" if same else f"{matcher.ratio():.3f}", f"want {len(want)} got {len(got)}")
    if show_diff:
        for tag, a, b, c, d in matcher.get_opcodes():
            if tag != "equal":
                print("   ", tag, want[a:b], "->", got[c:d])
    return same


def main():
    args, version, extra, show_diff, shape, paths = sys.argv[1:], VERSION, [], False, False, []
    while args:
        arg = args.pop(0)
        if arg == "--ver":
            version = args.pop(0)
        elif arg == "--flags":
            extra = args.pop(0).split()
        elif arg == "--diff":
            show_diff = True
        elif arg == "--shape":
            show_diff = shape = True
        else:
            paths.append(arg)
    if not paths or paths[0].startswith("-"):
        sys.exit(__doc__)
    for path in paths:
        compare(path, version, extra, show_diff, shape)


if __name__ == "__main__":
    main()
