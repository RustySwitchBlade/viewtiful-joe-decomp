#!/usr/bin/env python3
"""Find the original address of symbols a compiled unit needs but symbols.txt hasn't named.

For each unit, compares relocations in the compiled object (build/GVJE08/src/<unit>.o)
with the original split object (build/GVJE08/obj/<unit>.o) at the same place in the same
function: a call to `strncmp` in one lines up with a call to `fn_XXXXXXXX` in the other.

Usage: python3 tools/resolve_undefined.py <symbol> [<symbol>...]
Prints `name -> placeholder` pairs; it doesn't edit anything.
"""
import glob
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import game  # noqa: E402
from data_ranges import text_relocs  # noqa: E402


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    wanted = set(sys.argv[1:])
    found = {}
    for built in glob.glob(str(game.BUILT / "src/**/*.o"), recursive=True):
        unit = Path(built).relative_to(game.BUILT / "src")
        orig = game.BUILT / "obj" / unit
        if not orig.exists():
            continue
        a, b = text_relocs(Path(built)), text_relocs(orig)
        for key, (sym, _) in a.items():
            if sym in wanted and key in b:
                found.setdefault(sym, set()).add(b[key][0])
    for sym in sorted(wanted):
        print(f"{sym} -> {', '.join(sorted(found.get(sym, []))) or '(not found)'}")


if __name__ == "__main__":
    main()
