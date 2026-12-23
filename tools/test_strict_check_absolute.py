#!/usr/bin/env python3
"""Prove the strict check's table of hardware addresses (strict_check.ABSOLUTE) can't hide a mistake.

  python3 tools/test_strict_check_absolute.py

fn_801A411C writes vertices to the GX FIFO through the GXWGFifo symbol, which is hardware at
0xCC008000 and so isn't in symbols.txt. Each case compiles src/game/fn_801A256C.c, as it is or
with one thing broken, and says what the strict check has to answer. Exits non-zero if any
case gives another answer.
"""
import copy
import sys
import tempfile
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import strict_check

UNIT = "game/fn_801A256C.c"
FN = "fn_801A411C"
DECLARATION = "extern volatile Pipe GXWGFifo[];"
STORE = "GXWGFifo[0].s16v = y;"
NOT_IN_DOL = "isn't in main.dol"


def compile_text(text):
    with tempfile.TemporaryDirectory() as td:
        src, obj = Path(td) / "x.c", Path(td) / "out.o"
        src.write_text(text)
        r = decomp.compile_source(src, obj)
        if not obj.exists():
            raise RuntimeError(f"doesn't compile:\n{r.stdout}{r.stderr}")
        return strict_check.Elf(obj)


@contextmanager
def absolute(table):
    saved = dict(strict_check.ABSOLUTE)
    strict_check.ABSOLUTE.clear()
    strict_check.ABSOLUTE.update(table)
    try:
        yield
    finally:
        strict_check.ABSOLUTE.clear()
        strict_check.ABSOLUTE.update(saved)


@contextmanager
def without_change():
    """The checker as it was before ABSOLUTE existed: no undefined symbol has an absolute address."""
    saved = strict_check.absolute_address
    strict_check.absolute_address = lambda name: None
    try:
        yield
    finally:
        strict_check.absolute_address = saved


def outcome(elf):
    """(passed, problems), or the exception the check raised."""
    try:
        result = strict_check.check_function(elf, FN, unit=UNIT)
    except Exception as e:
        return ("raised", type(e).__name__, str(e))
    return (result.ok, tuple(result.problems))


def replaced(text, old, new, count=-1):
    if old not in text:
        raise RuntimeError(f"{UNIT} no longer contains {old!r}")
    return text.replace(old, new, count)


def with_fifo_reloc(elf, change):
    """A copy of the object whose first @l reference to GXWGFifo is (offset, kind, sym, addend) -> change(...)."""
    edited = copy.copy(elf)
    edited.relocs = {section: list(entries) for section, entries in elf.relocs.items()}
    for entries in edited.relocs.values():
        for i, (offset, kind, sym, addend) in enumerate(entries):
            if kind == strict_check.R_LO and elf.symbols[sym]["name"] == "GXWGFifo":
                entries[i] = change(offset, kind, sym, addend)
                return edited
    raise RuntimeError("the object has no @l reference to GXWGFifo")


def symbol_section(elf, name):
    symbol = next(s for s in elf.symbols if s["name"] == name)
    index = symbol["shndx"]
    if index == strict_check.SHN_COMMON:
        return "COMMON"
    return elf.sections[index]["name"] or "undefined"


def main():
    source = (ROOT / "src" / UNIT).read_text()
    good = compile_text(source)
    failures = []

    def expect(number, title, got, right, detail=""):
        verdict = "ok" if right else "WRONG"
        print(f"{number}. {title}: {verdict}")
        for line in (detail or describe(got)).splitlines():
            print(f"     {line}")
        if not right:
            failures.append(number)

    def describe(got):
        if got[0] == "raised":
            return f"raised {got[1]}: {got[2]}"
        if got[0]:
            return "passes"
        more = f" (+{len(got[1]) - 1} more)" if len(got[1]) > 1 else ""
        return f"fails: {got[1][0]}{more}"

    def fails_with(got, text):
        return got[0] is False and any(text in p for p in got[1])

    got = outcome(good)
    expect(1, "the table as it is, the source as it is: passes", got, got[0] is True)

    with absolute({"GXWGFifo": 0xCC008002}):
        got = outcome(good)
    expect(2, "the table says 0xCC008002: fails", got, fails_with(got, "doesn't fit the original's 0x8000"))

    # The compiler answers GXWGFifo[1] with different code, so the address comparison is also tried
    # alone: the same object with one reference's addend moved by 2, which is what [1] means.
    source_got = outcome(compile_text(replaced(source, STORE, STORE.replace("[0]", "[1]"), 1)))
    got = outcome(with_fifo_reloc(good, lambda offset, kind, sym, addend: (offset, kind, sym, addend + 2)))
    expect(3, "one store goes to GXWGFifo[1]: fails, in the source and as a relocation alone", got,
           source_got[0] is False and got[0] is False and len(got[1]) == 1 and "doesn't fit the original's 0x8000" in got[1][0],
           f"source: {describe(source_got)}\nrelocation: {describe(got)}")

    with absolute({}):
        got = outcome(good)
    expect(4, "the table is empty: fails as it did before the table existed", got,
           got[0] is False and len(got[1]) == 1 and got[1][0].endswith(f"0xCC008000+0x0 {NOT_IN_DOL}"))

    inside = strict_check.symbols().by_name[FN][1]
    with absolute({"GXWGFifo": inside}):
        got = outcome(good)
    expect(5, f"the table names an address inside main.dol (0x{inside:08X}): refuses to run", got,
           got[0] == "raised" and got[1] == "ValueError" and "is inside main.dol" in got[2])

    other = "GXWGFifoOther"
    assert other not in strict_check.symbols().by_name and other not in strict_check.ABSOLUTE
    elf = compile_text(replaced(source, "GXWGFifo", other))
    got = outcome(elf)
    with without_change():
        before = outcome(elf)
    expect(6, f"another undefined name ({other}): fails as it did before", got,
           got == before and fails_with(got, NOT_IN_DOL))

    # A source that defines GXWGFifo itself has no hardware behind the name: the table must not
    # change what the check says about it, and what it says must be a failure, in every form.
    definitions = {"uninitialized": "volatile Pipe GXWGFifo[64];",
                   "initialized": "volatile Pipe GXWGFifo[64] = {{1}};",
                   "in .bss by attribute": 'volatile Pipe GXWGFifo[64] __attribute__((section(".bss")));'}
    lines, same = [], True
    for label, definition in definitions.items():
        elf = compile_text(replaced(source, DECLARATION, definition))
        got = outcome(elf)
        with without_change():
            before = outcome(elf)
        same = same and got == before and got[0] is False
        lines.append(f"{label} ({symbol_section(elf, 'GXWGFifo')}): {describe(got)}"
                     + ("" if got == before else f"\nBUT without the table: {describe(before)}"))
    expect(7, "the source defines GXWGFifo itself: fails, with and without the table", None, same, "\n".join(lines))

    # The other way to reach a symbol is small data, through r13. A scalar declaration makes the
    # compiler do that, with different code; the relocation alone is tried too.
    scalar = replaced(replaced(source, DECLARATION, "extern volatile Pipe GXWGFifo;"), "GXWGFifo[0].", "GXWGFifo.")
    source_got = outcome(compile_text(scalar))
    got = outcome(with_fifo_reloc(good, lambda offset, kind, sym, addend: (offset, strict_check.R_SDA21, sym, addend)))
    expect(8, "GXWGFifo reached as small data: fails, in the source and as a relocation alone, and says why", got,
           source_got[0] is False and got[0] is False and len(got[1]) == 1 and "refers to 0xCC008000, the original uses" in got[1][0],
           f"source: {describe(source_got)}\nrelocation: {describe(got)}")

    # The rule that catches the .bss case above must still let real uninitialized data through.
    d = strict_check.dol()
    start, length = d.bss
    loaded = next(s for s, content in d.segments if start <= s < start + length)
    answers = (d.uninitialized(start, 0x40), d.uninitialized(loaded, 4), d.uninitialized(loaded - 4, 8),
               d.uninitialized(start - 4, 8), d.uninitialized(0xCC008000, 0x80))
    expect(9, "main.dol's cleared memory counts as uninitialized data; loaded sections and hardware don't", None,
           answers == (True, False, False, False, False),
           f"cleared 0x{start:08X}+0x{length:X}, with a loaded section at 0x{loaded:08X}: {answers}")

    print(f"{9 - len(failures)} of 9 as required" + (f"; WRONG: {failures}" if failures else ""))
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
