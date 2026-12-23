#!/usr/bin/env python3
"""Find where a compiled unit's data section sits in the original DOL by its contents.

For sections no kept code references (so tools/data_ranges.py can't place them): search the
original DOL for the compiled bytes, treating relocated words as wildcards. An SDK version
string's build date differs from tww's, so everything after "build: " in a "<< Dolphin SDK"
string is a wildcard too.

Usage: python3 tools/find_data.py <unit> <section> [<lo> <hi>]   (addresses in hex)
Prints every matching address.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import data_ranges  # noqa: E402
import game  # noqa: E402
from promote_unit import read_dol  # noqa: E402


def section_bytes(obj, sec):
    out = data_ranges.run("-s", "-j", sec, obj)
    data = bytearray()
    for line in out.splitlines():
        m = re.match(r" [0-9a-f]{4,} ((?:[0-9a-f]{2,8} ?){1,4})", line)
        if m:
            data += bytes.fromhex(m.group(1).replace(" ", ""))
    return bytes(data)


def pattern(unit, sec):
    obj = game.BUILT / "src" / f"{unit}.o"
    data = section_bytes(obj, sec)
    size = data_ranges.section_sizes(obj)[sec]
    data = data.ljust(size, b"\0")
    mask = [True] * size
    for (s, off), _ in data_ranges.relocs(obj).items():
        if s == sec:
            for i in range(off, min(off + 4, size)):
                mask[i] = False
    i = data.find(b"<< Dolphin SDK")
    if i >= 0:
        j = data.index(b"build: ", i) + len(b"build: ")
        k = data.index(b" >>\0", j)
        for x in range(j, k):
            mask[x] = False
    return data, mask


def data_segments():
    """(address, size) of the original DOL's data segments."""
    d = game.DOL.read_bytes()
    addrs, sizes = (struct.unpack(">18I", d[i:i + 0x48]) for i in (0x48, 0x90))
    return [(a, s) for a, s in list(zip(addrs, sizes))[7:] if s]


def search(unit, sec, lo=None, hi=None):
    """Every 4-byte aligned address in [lo, hi) (default: all data segments) where the section's
    contents appear."""
    data, mask = pattern(unit, sec)
    rx = re.compile(b"".join(re.escape(bytes([b])) if m else b"." for b, m in zip(data, mask)), re.S)
    read = read_dol()
    out = []
    for a, n in ([(lo, hi - lo)] if lo is not None else data_segments()):
        blob = read(a, n)
        out += [a + i for i in range(0, n - len(data) + 1, 4) if rx.match(blob, i)]
    return out, len(data)


def main():
    if len(sys.argv) not in (3, 5):
        sys.exit(__doc__)
    unit, sec = sys.argv[1], sys.argv[2]
    lo, hi = (int(a, 16) for a in sys.argv[3:5]) if len(sys.argv) > 4 else (None, None)
    addrs, size = search(unit, sec, lo, hi)
    for a in addrs:
        print(f"0x{a:08X} size 0x{size:X}")


if __name__ == "__main__":
    main()
