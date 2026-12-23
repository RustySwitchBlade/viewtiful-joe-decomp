#!/usr/bin/env python3
"""Try every combination of alternatives in an HVQM4 codec draft, compiling each with CodeWarrior.

  python3 tools/cw_variants.py FN TEMPLATE.c

Mark each choice as @name[first|second|third]@ anywhere in the template. Write ~~ for a literal |, because
| separates alternatives. Each compile takes about 15 ms, so hundreds of combinations are cheap, but the
count multiplies, so keep an eye on it. Prints the best four, and writes the best to
build/wip/cw/variants/FN.c for `tools/cw_check.py --diff`.

This is usually the fastest way to settle types, declaration order and statement order by hand.
"""
import difflib
import itertools
import re
import sys
from pathlib import Path

import cw_check
import decomp

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/wip/cw/variants"
CHOICE = re.compile(r"@(\w+)\[(.*?)\]@", re.S)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    fn, template = sys.argv[1], Path(sys.argv[2]).read_text()
    OUT.mkdir(parents=True, exist_ok=True)
    choices = CHOICE.findall(template)
    want = [normal for normal, _ in decomp.original(fn)]
    results = []
    for combo in itertools.product(*(alternatives.split("|") for _, alternatives in choices)):
        text = template
        for (name, alternatives), picked in zip(choices, combo):
            text = text.replace(f"@{name}[{alternatives}]@", picked)
        text = text.replace("~~", "|")
        path = OUT / f"{fn}.c"
        path.write_text(text)
        listing, error = cw_check.disassemble(path)
        if listing is None:
            results.append((-1.0, False, combo, text, error))
            continue
        got = cw_check.instructions(listing, fn)
        ratio = difflib.SequenceMatcher(None, want, got, autojunk=False).ratio()
        results.append((ratio, want == got, combo, text, ""))
    results.sort(key=lambda r: -r[0])
    print(len(results), "combinations")
    for ratio, matched, combo, _, _ in results[:4]:
        print(f"{ratio:.3f}", "MATCH" if matched else "", [c[:40] for c in combo])
    if results[0][0] < 0:
        print(results[0][4][-500:])
    (OUT / f"{fn}.c").write_text(results[0][3])


if __name__ == "__main__":
    main()
