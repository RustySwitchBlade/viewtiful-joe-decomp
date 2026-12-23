#!/usr/bin/env python3
"""Print a function's original assembly with float constants shown by value.

  python3 tools/compact_asm.py FN [FN...]

Same listing as tools/show_asm.py, but the `lis rN, lbl_...@ha` lines of
constant loads are dropped and `lfs fN, lbl_X@l(rM)` becomes `lfs fN, <value>`
(`lfd` likewise, read as a double). Values are read from the original DOL.
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

import game

ROOT = Path(__file__).resolve().parent.parent
DOL = game.DOL.read_bytes()
SECTIONS = [
    (struct.unpack(">I", DOL[i * 4:i * 4 + 4])[0],
     struct.unpack(">I", DOL[0x48 + i * 4:0x4C + i * 4])[0],
     struct.unpack(">I", DOL[0x90 + i * 4:0x94 + i * 4])[0])
    for i in range(18)
]


def value(address, double):
    for offset, start, size in SECTIONS:
        if start <= address < start + size:
            at = offset + address - start
            if double:
                return "%.10g" % struct.unpack(">d", DOL[at:at + 8])[0]
            return "%.9g" % struct.unpack(">f", DOL[at:at + 4])[0]
    return "?"


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    for name in sys.argv[1:]:
        listing = subprocess.run(
            [sys.executable, str(ROOT / "tools/show_asm.py"), name],
            stdout=subprocess.PIPE, text=True, cwd=ROOT).stdout
        for line in listing.split("\n"):
            high = re.match(r"lis r\d+, lbl_([0-9A-F]{8})@ha", line)
            if high and game.RODATA[0] <= int(high.group(1), 16) < game.RODATA[1]:
                continue
            load = re.search(r"(lfs|lfd) (f\d+), lbl_([0-9A-F]{8})@l\(r\d+\)", line)
            if load:
                line = "%s %s, <%s>" % (
                    load.group(1), load.group(2),
                    value(int(load.group(3), 16), load.group(1) == "lfd"))
            print(line)


if __name__ == "__main__":
    main()
