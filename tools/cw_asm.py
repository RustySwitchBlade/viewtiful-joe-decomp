#!/usr/bin/env python3
"""Write a CodeWarrior `asm` function from an HVQM4 codec function's original disassembly.

  python3 tools/cw_asm.py FN OUT.c

Only for code that really looks hand-written, such as the motion copy routines with their lwzux and
rlwimi runs. A generated `asm` unit matches by construction, so it says nothing about the original source.
Say so when you land one.
"""
import re
import sys
from pathlib import Path

import decomp


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    fn, out = sys.argv[1:]
    body = []
    for line in decomp.function_asm(fn).splitlines():
        if line.startswith("/*"):
            body.append("    " + re.sub(r"\s+", " ", line.split("*/", 1)[1].strip()))
        elif re.match(r"^\.L_\w+:", line):
            body.append(line)
    text = "\n".join(body).replace(".L_", "L_")
    Path(out).write_text(f"asm void {fn}(void) {{\n    nofralloc\n{text}\n}}\n")


if __name__ == "__main__":
    main()
