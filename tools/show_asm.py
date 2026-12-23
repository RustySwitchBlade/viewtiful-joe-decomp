#!/usr/bin/env python3
"""Print functions' original assembly in the shortest form that's still enough to write C from.

  python3 tools/show_asm.py FN [FN ...]                  one or more functions, linked or not, in full
  python3 tools/show_asm.py --next LO HI MIN MAX COUNT   the next COUNT unlinked functions in address
                                                         order between LO and HI (hex), MIN to MAX bytes

--next leaves out the stack frame and prints the value of each float constant. `GAME` stands for
lbl_803381B0, the main work struct (include/game.h).
"""
import re
import sys

import autogen_game as auto
import decomp
import game

STACK_FRAME = re.compile(r"(mflr|mtlr|stwu r1|addi r1, r1|blr$|stw r0, 0x\w+\(r1\)$|lwz r0, 0x\w+\(r1\)$)")


def lines(asm):
    text = re.sub(r"/\* [0-9A-F]+ [0-9A-F]+  [0-9A-F ]+\*/\s*", "", asm)
    text = text.replace(f"{game.WORK_STRUCT}@sda21(r0)", "GAME").replace("@sda21(r0)", "@s")
    return text.splitlines()[1:-1]


def show(names):
    for fn in names:
        body = lines(decomp.function_asm(fn))
        print("=====", fn, sum(not line.endswith(":") for line in body) * 4)
        print("\n".join(body))


def show_next(lo, hi, smallest, largest, count):
    unlinked = auto.unlinked_asm()
    auto.load_floats()
    sizes = {fn: len(auto.instructions(asm)) * 4 for fn, asm in unlinked.items()}
    found = [fn for fn in sorted(unlinked) if lo <= int(fn[3:], 16) < hi and smallest <= sizes[fn] <= largest]
    print(len(found), "candidates;", sum(sizes[fn] for fn in found), "bytes")
    for fn in found[:count]:
        print("=====", fn, sizes[fn])
        print("\n".join(line for line in lines(unlinked[fn]) if not STACK_FRAME.match(line)))
        labels = sorted(set(re.findall(r"lbl_[0-9A-F]+", unlinked[fn])))
        print("floats", {label[4:]: auto.FLOATS[label] for label in labels if label in auto.FLOATS})


def main():
    if len(sys.argv) < 2 or sys.argv[1] in ("-h", "--help"):
        sys.exit(__doc__)
    if sys.argv[1] == "--next":
        if len(sys.argv) != 7:
            sys.exit(__doc__)
        lo, hi, smallest, largest, count = sys.argv[2:]
        show_next(int(lo, 16), int(hi, 16), int(smallest), int(largest), int(count))
    else:
        show(sys.argv[1:])


if __name__ == "__main__":
    main()
