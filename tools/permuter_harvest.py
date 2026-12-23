#!/usr/bin/env python3
"""Score decomp-permuter outputs by instruction match count, not by penalty score.

The permuter's score weights registers/reorderings differently from `decomp.py check`,
so a candidate with a lower score can match fewer instructions. This walks the output
directories, compiles the most promising candidates, and reports the real counts.

Usage:
  python3 tools/permuter_harvest.py FN DIR [--top N] [--baseline FILE]
    FN            function name, e.g. fn_800E7BE8
    DIR           permuter working dir (contains output-*/source.c)
    --top N       check only the N lowest-score candidates (default 12)
    --baseline F  current best source; its count is printed for comparison
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DECOMP = ROOT / "tools/decomp.py"


MATCH = 10**6


def text(count):
    return "MATCH" if count == MATCH else f"{count} instructions"


def count(fn, src):
    r = subprocess.run([sys.executable, str(DECOMP), "check", fn, str(src)],
                       capture_output=True, text=True)
    out = r.stdout
    m = re.search(rf"{re.escape(fn)}: MATCH", out)
    if m:
        return MATCH
    m = re.search(rf"{re.escape(fn)}: (\d+)/(\d+) instructions match", out)
    return int(m.group(1)) if m else -1


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    fn, directory = args[0], Path(args[1])
    top = 12
    baseline = None
    if "--top" in args:
        top = int(args[args.index("--top") + 1])
    if "--baseline" in args:
        baseline = Path(args[args.index("--baseline") + 1])

    base = None
    if baseline and baseline.exists():
        base = count(fn, baseline)
        print(f"baseline {baseline}: {text(base)}")

    outs = []
    for d in directory.glob("output-*"):
        s = d / "score.txt"
        if s.exists() and (d / "source.c").exists():
            try:
                outs.append((int(s.read_text().strip()), d))
            except ValueError:
                pass
    outs.sort()
    best = None
    for score, d in outs[:top]:
        c = count(fn, d / "source.c")
        tag = ""
        if base is not None and c > base:
            tag = "  <-- better"
        print(f"score {score:6d}  {text(c)}  {d.name}{tag}")
        if best is None or c > best[0]:
            best = (c, d)
    if best:
        print(f"\nbest: {best[1]} ({text(best[0])})")


if __name__ == "__main__":
    main()
