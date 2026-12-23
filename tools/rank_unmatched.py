#!/usr/bin/env python3
"""Rank unmatched functions by a static complexity estimate, not a proof of difficulty.

Filters obsolete generated assembly aliases against current symbols/splits.
Score = instructions + 4*conditional branches + 8*backedges + 2*calls
        + 16*indirect calls. Semantic complexity and matching obstacles need review.

  python3 tools/rank_unmatched.py [--limit 20] [--codec]
"""
import argparse
import re

import autogen_game as auto
import game
import strict_check


def rankings(codec=False):
    symbols = strict_check.symbols().by_name
    rows = []
    for name, body in auto.unlinked_asm().items():
        symbol = symbols.get(name)
        if not symbol or symbol[0] != ".text":
            continue
        start, size = symbol[1:]
        if codec and not game.CODEC_CODE[0] <= start < game.CODEC_CODE[1]:
            continue
        instructions = auto.instructions(body)
        if len(instructions) * 4 != size:
            continue
        branches = calls = indirect = backedges = 0
        for address, instruction in re.findall(r"^/\* ([0-9A-F]+).*?\*/\s*(.+)$", body, re.M):
            op = instruction.split()[0].rstrip("+-")
            calls += op in ("bl", "blrl", "bctrl")
            indirect += op in ("blrl", "bctrl")
            conditional = op.startswith("b") and op not in ("b", "bl", "blr", "blrl", "bctr", "bctrl")
            branches += conditional
            target = re.search(r"(?:\.L_|lbl_)([0-9A-F]+)", instruction)
            if (op == "b" or conditional) and target:
                backedges += start <= int(target[1], 16) < int(address, 16)
        score = len(instructions) + 4 * branches + 8 * backedges + 2 * calls + 16 * indirect
        rows.append((score, size, branches, backedges, calls, indirect, name))
    return sorted(rows, reverse=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--limit", type=int, default=20)
    parser.add_argument("--codec", action="store_true")
    args = parser.parse_args()
    print("Score  Bytes  Branches  Backedges  Calls  Indirect  Function")
    for score, size, branches, backedges, calls, indirect, name in rankings(args.codec)[:args.limit]:
        print(f"{score:5d} {size:6d} {branches:9d} {backedges:10d} {calls:6d} {indirect:9d}  {name}")


if __name__ == "__main__":
    main()
