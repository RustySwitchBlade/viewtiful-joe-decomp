#!/usr/bin/env python3
"""Compile hand drafts and show how close each one is to the original, in a few milliseconds each.

  python3 tools/hand_check.py [--save] FILE.c [FILE.c ...]

The file name gives the function, so fn_80012345_v2.c tests fn_80012345, linked or not. Prints MATCH, or the score
and each difference as `want -> got`. --save copies matches to build/wip/auto/ for
`autogen_game.py land`. tools/strict_check.py decides what a match is, so a draft that only differs
in text (`lis r9,0x8020` with no relocation in the original) still counts.
"""
import difflib
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import autogen_game as auto
import decomp
import match_search as search
import strict_check

ROOT = Path(__file__).resolve().parents[1]


def check(path, save):
    path = Path(path).resolve()
    fn = decomp.function_name(path)
    text = path.read_text()
    try:
        asm = decomp.function_asm(fn)
    except SystemExit as error:
        print(f"{path.name}: the file name has to be the function's: {error}")
        return
    want = search.wanted(asm, fn, strict_check.symbols().by_name[fn][1])
    got = search.compile_fast(fn, text)
    if got is None:
        result = subprocess.run([sys.executable, ROOT / "tools/decomp.py", "check", fn, path],
                                capture_output=True, text=True)
        print(fn, "doesn't compile:\n", (result.stdout + result.stderr)[-800:])
        return
    if len(got) == len(want):
        result = strict_check.verify_source(fn, path)
        if result is not None and result.ok:
            print(fn, "MATCH", len(want) * 4, "B; strict ok")
            if save:
                auto.AUTO.mkdir(parents=True, exist_ok=True)
                (auto.AUTO / f"{fn}.c").write_text(text)
            return
        if got == want:
            print(fn, "instructions match, strict check doesn't:", getattr(result, "problems", result))
            return
    print(fn, len(want), len(got), f"{search.Scorer(want)(got):.3f}")
    for tag, a, b, c, d in difflib.SequenceMatcher(None, want, got, autojunk=False).get_opcodes():
        if tag != "equal":
            print("   ", tag, want[a:b], "->", got[c:d])


def main():
    paths = [arg for arg in sys.argv[1:] if not arg.startswith("--")]
    if not paths:
        sys.exit(__doc__)
    search.SCRATCH = tempfile.mkdtemp(prefix="vjhand", dir="/dev/shm")
    try:
        for path in paths:
            check(path, "--save" in sys.argv)
    finally:
        shutil.rmtree(search.SCRATCH, ignore_errors=True)


if __name__ == "__main__":
    main()
