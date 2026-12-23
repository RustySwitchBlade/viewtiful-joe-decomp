#!/usr/bin/env python3
"""Prove the strict check reports data that overlaps another unit, and only that.

  python3 tools/test_strict_check_overlap.py

A linked function's constants lie in the range splits.txt gives its own unit, which is no overlap. The
strict check used to report it as one, unless the caller named the unit. fn_80032E28 and fn_80032EF8
are linked from units of their own, one after the other in .text and in .rodata: one source with both
functions compiles to the right code and the right constants, but takes the place of two units. Exits
non-zero if any case gives another answer.
"""
import sys
import tempfile
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import game
import strict_check

FIRST, SECOND = "fn_80032E28", "fn_80032EF8"
CASES = 6


def source(fn):
    return (ROOT / "src/game" / f"{fn}.c").read_text()


def verify(fn, text):
    """(passed, problems) of a source that hasn't said which unit it's for."""
    with tempfile.TemporaryDirectory() as td:
        path = Path(td) / f"{fn}.c"
        path.write_text(text)
        result = strict_check.verify_source(fn, path)
    if result is None:
        raise RuntimeError(f"{fn}: doesn't compile")
    return result.ok, result.problems


@contextmanager
def without_ranges(fn, *sections):
    """splits.txt as it would be if fn's unit had no range in these sections."""
    units = strict_check.unit_ranges()
    saved = {section: units[section] for section in sections}
    for section in sections:
        units[section] = [entry for entry in units[section] if entry[2] != f"game/{fn}.c"]
    try:
        yield
    finally:
        units.update(saved)


def every_linked_function():
    """(checked, failed) for the built game objects, without naming the unit each is linked from."""
    checked, failed = 0, []
    for unit in sorted({unit for ranges in strict_check.unit_ranges().values() for _, _, unit in ranges}):
        path = (game.BUILT / "src" / unit).with_suffix(".o")
        if not unit.startswith(f"{game.GAME_UNITS}/") or not path.exists():
            continue
        elf = strict_check.Elf(path)
        for symbol in elf.symbols:
            if symbol["type"] == 2 and symbol["shndx"] != strict_check.SHN_UNDEF and symbol["name"] in strict_check.symbols().by_name:
                checked += 1
                if not strict_check.check_function(elf, symbol["name"]).ok:
                    failed.append(symbol["name"])
    return checked, failed


def main():
    failures = []

    def expect(number, title, right, detail):
        print(f"{number}. {title}: {'ok' if right else 'WRONG'}\n     {detail}")
        if not right:
            failures.append(number)

    def overlaps(got, other):
        return got[0] is False and len(got[1]) == 1 and got[1][0].startswith(".rodata") and f"overlaps game/{other}.c" in got[1][0]

    def describe(got):
        return "passes" if got[0] else "fails: " + "; ".join(got[1])

    got = verify(FIRST, source(FIRST))
    expect(1, "a linked function with constants, its own source: passes", got[0], describe(got))

    checked, failed = every_linked_function()
    expect(2, "every function in the built game objects, without naming its unit: passes", checked and not failed,
           f"{checked} functions, {len(failed)} fail {failed[:5] or ''}")

    both = source(FIRST) + source(SECOND)
    got = verify(FIRST, both)
    expect(3, "a source that also holds the next unit's function and constants: overlaps that unit", overlaps(got, SECOND), describe(got))
    got = verify(SECOND, both)
    expect(4, "the same source, checked for the other function: overlaps the first unit", overlaps(got, FIRST), describe(got))

    with without_ranges(FIRST, ".text", ".rodata"):
        alone, got = verify(FIRST, source(FIRST)), verify(FIRST, both)
    expect(5, "the function isn't linked yet: its source passes, the source with both overlaps the next unit",
           alone[0] and overlaps(got, SECOND), f"alone: {describe(alone)}; both: {describe(got)}")

    with without_ranges(FIRST, ".text"):
        got = verify(FIRST, source(FIRST))
    expect(6, "the function isn't linked yet and a unit has its constants already: overlaps that unit", overlaps(got, FIRST), describe(got))

    print(f"{CASES - len(failures)} of {CASES} as required" + (f"; WRONG: {failures}" if failures else ""))
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
