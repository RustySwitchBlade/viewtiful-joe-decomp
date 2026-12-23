#!/usr/bin/env python3
"""List groups of unlinked game functions with the same instruction shape, biggest payoff first.

  python3 tools/twin_families.py [COUNT]
  python3 tools/twin_families.py FN        the game functions with FN's shape, linked or not

Solving one member usually solves the rest: see tools/twin.py and `autogen_game.py family`. Each row
is the bytes a solution would unlock, the member count, the size of each, then the first few addresses.
"""
import collections
import re
import sys

import autogen_game as auto
import decomp
import game


def shape(line):
    line = re.sub(r"\b(fn|lbl)_[0-9A-F]+", "SYM", line)
    line = re.sub(r"\.L_[0-9A-F]+", "L", line)
    return re.sub(r"(?<![rf\w])-?0x[0-9a-f]+|(?<![rf\w])-?\d+", "N", line)


def shape_of(asm):
    return tuple(shape(line) for line in auto.instructions(asm))


def in_game(fn):
    return game.GAME_CODE[0] <= int(fn[3:], 16) < game.GAME_CODE[1]


def twins_of(fn):
    everything, unlinked = auto.all_asm(), auto.unlinked_asm()
    wanted = shape_of(decomp.function_asm(fn))
    twins = [other for other, asm in sorted(everything.items()) if other != fn and in_game(other) and shape_of(asm) == wanted]
    print(f"{len(twins)} other functions have the shape of {fn}, {len(wanted) * 4} bytes")
    for other in twins:
        print(other, "not linked" if other in unlinked else "linked")


def main():
    if sys.argv[1:2] and sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    if len(sys.argv) > 1 and not sys.argv[1].isdigit():
        return twins_of(sys.argv[1])
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    groups = collections.defaultdict(list)
    for fn, asm in auto.unlinked_asm().items():
        if in_game(fn):
            groups[shape_of(asm)].append(fn)
    families = [(len(fns) * len(key) * 4, len(fns), len(key) * 4, fns) for key, fns in groups.items() if len(fns) >= 2]
    families.sort(reverse=True)
    print(len(families), "families,", sum(f[1] for f in families), "functions,", sum(f[0] for f in families), "bytes")
    for total, members, size, fns in families[:count]:
        print(total, members, size, " ".join(fn[3:] for fn in fns[:4]))


if __name__ == "__main__":
    main()
