#!/usr/bin/env python3
"""Find functions whose original assembly is identical to an already-matched function.

Copies of a matched function can often be linked by cloning its C and renaming it.
A function counts as matched when configure.py links the unit it's in as Matching.
tools/twin_families.py also finds functions that differ in their numbers.

Usage: python3 tools/duplicates.py [--game]
  --game   only consider game functions (fn_80xxxxx) and skip SDK names
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autogen_game as auto  # noqa: E402
import decomp  # noqa: E402
import game  # noqa: E402


def groups():
    """{instructions: {(address, name)}} of every function of the original."""
    out = {}
    for path in (game.BUILT / "asm").rglob("*.s"):
        text = path.read_text()
        for m in re.finditer(r"^\.fn (\S+),.*?^\.endfn \1$", text, re.S | re.M):
            name = m.group(1)
            ins = tuple(
                decomp.norm(line.split("*/", 1)[1].strip(), "@" in line)
                for line in m.group(0).splitlines()
                if "*/" in line
            )
            if ins:
                address = int(re.search(r"^/\* ([0-9A-F]{8}) ", m.group(0), re.M).group(1), 16)
                out.setdefault(ins, set()).add((address, name))
    return out


def main():
    if sys.argv[1:] not in ([], ["--game"]):
        sys.exit(__doc__)
    game_only = "--game" in sys.argv
    ranges = auto.linked_ranges()
    found = 0
    for ins, functions in groups().items():
        if len(functions) < 2:
            continue
        matched = {f for f in functions if any(start <= f[0] < end for start, end in ranges)}
        ms = sorted(name for _, name in matched)
        um = sorted(name for _, name in functions - matched)
        if game_only:
            ms = [n for n in ms if n.startswith("fn_80")]
            um = [n for n in um if n.startswith("fn_80")]
        if not (ms and um):
            continue
        found += 1
        print(f"{len(ins):4d} ins  matched={ms[0]:16s} unmatched={','.join(um)}")
    print(f"\n{found} candidate groups")


if __name__ == "__main__":
    main()
