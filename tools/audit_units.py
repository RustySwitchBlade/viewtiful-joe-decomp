#!/usr/bin/env python3
"""Audit configured units against the source tree.

Catches the failure mode where a function's .c was committed but the unit was never
added to configure.py (or never got a split), so it silently does not count even though
`decomp.py check` printed MATCH.

Usage: python3 tools/audit_units.py
Exit code is non-zero if anything is wrong.
"""
import re
import sys
from pathlib import Path

import game

ROOT = Path(__file__).resolve().parents[1]
CONFIGURE = game.CONFIGURE
SPLITS = game.SPLITS
SRC = ROOT / "src"


def configured_units():
    text = CONFIGURE.read_text()
    units = []
    for m in re.finditer(r'Object\(\s*(\w+)\s*,\s*"([^"]+\.c)"', text):
        units.append((m.group(1), m.group(2)))
    return units


def split_units():
    text = SPLITS.read_text()
    out = set()
    for block in text.split("\n\n"):
        first = block.splitlines()[0].strip() if block.strip() else ""
        if first.endswith(".c:"):
            out.add(first[:-1])
    return out


def main():
    if len(sys.argv) > 1:
        sys.exit(__doc__)
    units = configured_units()
    splits = split_units()
    by_path = {path: status for status, path in units}
    problems = []
    warnings = []

    # 1. source files that are not configured at all
    for path in sorted(SRC.rglob("*.c")):
        rel = path.relative_to(SRC).as_posix()
        if rel not in by_path:
            problems.append(f"ORPHAN  {rel}: file exists but is not in configure.py")

    # 2. configured units whose source is missing
    for status, rel in units:
        if not (SRC / rel).exists():
            where = problems if status == "Matching" else warnings
            where.append(f"MISSING {rel}: configured ({status}) but no source file")

    # 3. Matching units with no split entry
    for status, rel in units:
        if status == "Matching" and rel not in splits:
            problems.append(f"NOSPLIT {rel}: Matching but absent from splits.txt")

    # 4. split entries with no configured unit
    for rel in sorted(splits):
        if rel not in by_path:
            problems.append(f"STALE   {rel}: split exists but unit is not configured")

    matching = sum(1 for s, _ in units if s == "Matching")
    print(f"{len(units)} configured units, {matching} Matching, {len(splits)} splits")
    for w in warnings:
        print(f"WARN    {w}")
    if problems:
        print()
        for p in problems:
            print(p)
        print(f"\n{len(problems)} problem(s), {len(warnings)} warning(s)")
        return 1
    print(f"no problems ({len(warnings)} warning(s))")
    return 0


if __name__ == "__main__":
    sys.exit(main())
