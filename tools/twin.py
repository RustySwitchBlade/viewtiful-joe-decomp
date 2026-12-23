#!/usr/bin/env python3
"""Adapt a solved source to a function with the same instruction shape.

  python3 tools/twin.py SOURCE.c SOURCE_FN NEW_FN OUT.c

Compares the two functions' assembly line by line, then replaces symbols, hex numbers and float
literals in SOURCE.c. SOURCE_FN may already be linked. Check the result with tools/hand_check.py.
Numbers that map to more than one value are left alone, and floats like that are printed. A number
that means two things in the source, such as an offset and an argument, can still be replaced wrongly.
"""
import re
import sys
from pathlib import Path

import autogen_game as auto
import decomp

NUMBER = r"(?<![rf\w.])(?:0x[0-9a-f]+|\d+)\b"


def symbols(line):
    return re.findall(r"\b(?:fn|lbl)_[0-9A-F]+|\b[A-Z][A-Za-z]+[A-Z]\w+", line)


def numbers(line):
    return re.findall(NUMBER, re.sub(r"\b(?:fn|lbl)_\w+", "", line))


def literal(value):
    return (value if "." in value or "e" in value else value + ".0") + "f"


def main():
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    source, old_fn, new_fn, out = sys.argv[1:]
    auto.load_floats()
    old = auto.instructions(decomp.function_asm(old_fn))
    new = auto.instructions(decomp.function_asm(new_fn))
    if len(old) != len(new):
        print("different lengths:", len(old), len(new))

    renames, floats, values = {old_fn: new_fn}, {}, {}
    for a, b in zip(old, new):
        for x, y in zip(symbols(a), symbols(b)):
            if x != y:
                if x in auto.FLOATS and y in auto.FLOATS:
                    floats.setdefault(auto.FLOATS[x], set()).add(auto.FLOATS[y])
                renames.setdefault(x, y)
        for x, y in zip(numbers(a), numbers(b)):
            if int(x, 0) != int(y, 0):
                values.setdefault(int(x, 0), set()).add(int(y, 0))

    table = dict(renames)
    for value, targets in floats.items():
        if len(targets) == 1:
            table[literal(value)] = literal(next(iter(targets)))
        else:
            print("ambiguous float", value, targets)
    for value, targets in values.items():
        if len(targets) == 1:
            table[f"0x{value:X}"] = f"0x{next(iter(targets)):X}"
    print("symbols", {k: v for k, v in renames.items() if k != old_fn and not k.startswith(("lbl_801", "lbl_802"))})
    print("floats", floats)
    print("numbers", {hex(k): [hex(x) for x in v] for k, v in values.items()})

    pattern = re.compile("|".join(rf"(?<![\w.]){re.escape(k)}(?![\w.])" for k in sorted(table, key=len, reverse=True)))
    Path(out).write_text(pattern.sub(lambda m: table[m.group(0)], Path(source).read_text()))


if __name__ == "__main__":
    main()
