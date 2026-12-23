#!/usr/bin/env python3
"""Name a unit's placeholder functions (fn_XXXXXXXX) after the compiled code they match.

For every fn_ in the unit's original object, look for a compiled function of the same size
whose instructions are identical apart from relocated fields, and rename the symbol in
symbols.txt (keeping the compiled function's scope). Ambiguous or unmatched ones are reported.

Usage: python3 tools/name_functions.py <unit> [<unit>...]   (build first)
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import data_ranges  # noqa: E402
import find_data  # noqa: E402
import game  # noqa: E402

SYMBOLS = game.SYMBOLS


def functions(obj):
    """name -> (offset, size, global?)"""
    out = {}
    for line in data_ranges.run("-t", obj).splitlines():
        m = re.match(r"([0-9a-f]{8}) (.).{5}F \.text\s+([0-9a-f]{8})\s+(\S+)$", line)
        if m:
            out[m.group(4)] = (int(m.group(1), 16), int(m.group(3), 16), m.group(2) == "g")
    return out


def masked_text(obj):
    text = bytearray(find_data.section_bytes(obj, ".text"))
    for (sec, off), _ in data_ranges.relocs(obj).items():
        if sec == ".text":  # keep the opcode byte, drop the operand bits relocations touch
            text[off + 1:off + 4] = b"\0\0\0"
            text[off] &= 0xFC
    return bytes(text)


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    lines = SYMBOLS.read_text().splitlines()
    index = {l.split(" = ")[0]: i for i, l in enumerate(lines) if " = " in l}
    for unit in sys.argv[1:]:
        orig = game.BUILT / "obj" / f"{unit}.o"
        built = game.BUILT / "src" / f"{unit}.o"
        ofuncs, bfuncs = functions(orig), functions(built)
        otext, btext = masked_text(orig), masked_text(built)
        taken = set(ofuncs)
        for name, (off, size, _) in sorted(ofuncs.items()):
            if not name.startswith("fn_"):
                continue
            code = otext[off:off + size]
            cands = [b for b, (boff, bsize, _) in bfuncs.items()
                     if bsize == size and b not in taken and btext[boff:boff + bsize] == code]
            if len(cands) != 1:
                print(f"{unit}: {name}: {len(cands)} candidates {cands[:4]}")
                continue
            new = cands[0]
            taken.add(new)
            i = index[name]
            scope = "global" if bfuncs[new][2] else "local"
            line = re.sub(r"\s*scope:\w+", "", lines[i].replace(f"{name} = ", f"{new} = ", 1))
            lines[i] = f"{line} scope:{scope}"
            print(f"{unit}: {name} -> {new}")
    SYMBOLS.write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
