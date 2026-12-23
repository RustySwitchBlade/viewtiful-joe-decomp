#!/usr/bin/env python3
"""Prove the strict check compares the addresses a unit keeps in its own data.

  python3 tools/test_strict_check_data_addresses.py

A table of functions in a unit's .rodata is a word the linker fills in for each entry. Before
check_stored() those words were skipped: a wrong entry passed the strict check and only the hash
of the linked game could catch it (tools/test_strict_check.py found one on 2026-12-05, in
game/fn_8006CCA4.c). Each case compiles a linked unit, as it is or with one thing broken, and says
what the strict check has to answer. Exits non-zero if any case gives another answer.
"""
import copy
import random
import re
import sys
import tempfile
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import strict_check
import test_strict_check

TABLE_UNIT = "game/fn_8006CCA4.c"  # a table of five functions defined in other units
TABLE_FN = "fn_8006CCA4"
OWN_UNIT = "game/fn_80165364.c"  # a table of seven functions defined in the unit itself
# Every linked unit that keeps addresses in its data on 2026-12-05, and game/task.c, whose code
# takes the address of its own code (relocations in .text, which are instructions, not data).
UNITS = ["game/fn_8006CCA4.c", "game/fn_800CE558.c", "game/fn_801A45EC.c", "game/fn_80165364.c", "game/task.c"]


def compile_text(text):
    with tempfile.TemporaryDirectory() as td:
        src, obj = Path(td) / "x.c", Path(td) / "out.o"
        src.write_text(text)
        r = decomp.compile_source(src, obj)
        if not obj.exists():
            raise RuntimeError(f"doesn't compile:\n{r.stdout}{r.stderr}")
        return strict_check.Elf(obj)


def source(unit):
    return (ROOT / "src" / unit).read_text()


def functions_in(elf):
    table = strict_check.symbols().by_name
    return [s["name"] for s in elf.symbols
            if s["type"] == 2 and s["shndx"] not in (strict_check.SHN_UNDEF, strict_check.SHN_COMMON) and s["name"] in table]


def check_unit(elf, unit):
    """{function: (passed, problems)} for every function the object defines."""
    out = {}
    for fn in functions_in(elf):
        result = strict_check.check_function(elf, fn, unit=unit)
        out[fn] = (result.ok, tuple(result.problems))
    return out


@contextmanager
def without_change():
    """The checker as it was before check_stored() existed: addresses in data are not looked at."""
    saved = strict_check.check_stored
    strict_check.check_stored = lambda *args: None
    try:
        yield
    finally:
        strict_check.check_stored = saved


def replaced(text, old, new):
    if old not in text:
        raise RuntimeError(f"the source no longer contains {old!r}")
    return text.replace(old, new)


def with_data_reloc(elf, offset_wanted, change):
    """A copy of the object whose .rodata relocation at offset_wanted is changed by change(...)."""
    edited = copy.copy(elf)
    edited.relocs = {section: list(entries) for section, entries in elf.relocs.items()}
    rodata = elf.section_named(".rodata")
    for i, (offset, kind, sym, addend) in enumerate(edited.relocs[rodata]):
        if offset == offset_wanted:
            edited.relocs[rodata][i] = change(offset, kind, sym, addend)
            return edited
    raise RuntimeError(f"no .rodata relocation at 0x{offset_wanted:X}")


def symbol_index(elf, name):
    return next(i for i, s in enumerate(elf.symbols) if s["name"] == name)


def main():
    failures = []

    def expect(number, title, right, detail):
        print(f"{number}. {title}: {'ok' if right else 'WRONG'}")
        for line in detail.splitlines():
            print(f"     {line}")
        if not right:
            failures.append(number)

    def one(got):
        ok, problems = got
        if ok:
            return "passes"
        return f"fails: {problems[0]}" + (f" (+{len(problems) - 1} more)" if len(problems) > 1 else "")

    # 1. Nothing correct starts failing.
    lines, right = [], True
    for unit in UNITS:
        results = check_unit(compile_text(source(unit)), unit)
        bad = {fn: got for fn, got in results.items() if not got[0]}
        right = right and results and not bad
        lines.append(f"{unit}: {len(results)} functions, {len(bad)} fail"
                     + "".join(f"\n  {fn}: {one(got)}" for fn, got in bad.items()))
    expect(1, "every function of the units with addresses in data, and of game/task.c, passes", right, "\n".join(lines))

    text = source(TABLE_UNIT)
    good = compile_text(text)

    # 2. The case the mutation suite found: one entry names another function.
    broken = compile_text(re.sub(r"\bfn_8006CDBC\b", "fn_8006A4D8", text))
    got = check_unit(broken, TABLE_UNIT)[TABLE_FN]
    with without_change():
        before = check_unit(broken, TABLE_UNIT)[TABLE_FN]
    expect(2, "a table entry names another function: fails now, passed before", got[0] is False and before[0] is True
           and got[1] == (".rodata+0x0: holds the address of fn_8006A4D8, the original at 801FBE10 holds fn_8006CDBC",),
           f"now: {one(got)}\nbefore: {one(before)}")

    # 3. Two entries swapped: same functions, wrong places.
    swapped = replaced(text, "{fn_8006CDBC, fn_8006D00C,", "{fn_8006D00C, fn_8006CDBC,")
    got = check_unit(compile_text(swapped), TABLE_UNIT)[TABLE_FN]
    expect(3, "two table entries swapped: fails, once for each", got[0] is False and len(got[1]) == 2
           and "holds the address of fn_8006D00C" in got[1][0] and "holds the address of fn_8006CDBC" in got[1][1], one(got))

    # 4. The relocation alone, the source unchanged: the entry points 4 bytes into the function.
    got = check_unit(with_data_reloc(good, 0, lambda o, k, s, a: (o, k, s, a + 4)), TABLE_UNIT)[TABLE_FN]
    expect(4, "a table entry's addend moved by 4: fails", got[0] is False and len(got[1]) == 1
           and "holds the address of fn_8006CDBC+0x4" in got[1][0], one(got))

    # 5. A relocation kind that data can't be checked for is a failure, not a pass.
    got = check_unit(with_data_reloc(good, 0, lambda o, k, s, a: (o, strict_check.R_ADDR16, s, a)), TABLE_UNIT)[TABLE_FN]
    expect(5, "a table entry with another relocation type: fails and says it can't be checked", got[0] is False
           and any("relocation type 3 against fn_8006CDBC in data can't be checked" in p for p in got[1]), one(got))

    # 6. An entry pointing into the unit's own data is placed with the pool.
    rodata_symbol = next(i for i, s in enumerate(good.symbols)
                         if s["type"] == 3 and s["shndx"] == good.section_named(".rodata"))
    got = check_unit(with_data_reloc(good, 0, lambda o, k, s, a: (o, k, rodata_symbol, 8)), TABLE_UNIT)[TABLE_FN]
    expect(6, "a table entry pointing into the unit's own .rodata: placed, and fails here", got[0] is False
           and got[1] == (".rodata+0x0: holds the address of lbl_801FBE10+0x8, the original at 801FBE10 holds fn_8006CDBC",),
           one(got))

    # 7 and 8. A table of the unit's own functions.
    own = compile_text(source(OWN_UNIT))
    entry = 0x210  # fn_80166D78
    other = symbol_index(own, "fn_80167320")
    results = check_unit(with_data_reloc(own, entry, lambda o, k, s, a: (o, k, other, a)), OWN_UNIT)
    bad = {fn: got for fn, got in results.items() if not got[0]}
    expect(7, "an entry of a table of the unit's own functions names another of them: fails, and nothing else does",
           bad and all(got[1] == (".rodata+0x210: holds the address of fn_80167320, the original at 8020A958 holds fn_80166D78",)
                       for got in bad.values()) if bad else False,
           "\n".join(f"{fn}: {one(got)}" for fn, got in bad.items()) or "nothing fails")
    text_symbol = next(i for i, s in enumerate(own.symbols) if s["type"] == 3 and s["shndx"] == own.symbols[other]["shndx"])
    target = own.symbols[symbol_index(own, "fn_80166D78")]["value"]
    results = check_unit(with_data_reloc(own, entry, lambda o, k, s, a: (o, k, text_symbol, target)), OWN_UNIT)
    bad = {fn: got for fn, got in results.items() if not got[0]}
    expect(8, "the same entry written as .text plus an offset, to the right function: passes", not bad,
           "\n".join(f"{fn}: {one(got)}" for fn, got in bad.items()) or f"{len(results)} functions pass")

    # 9. The exact case tools/test_strict_check.py generates for this unit.
    table = strict_check.symbols()
    every_fn = [n for n, e in table.by_name.items() if n.startswith("fn_") and e[0] == ".text"]
    data = [n for n, e in table.by_name.items() if n.startswith("lbl_") and e[0] in (".rodata", ".data", ".bss")]
    cases = dict(test_strict_check.mutations(TABLE_FN, text, random.Random(TABLE_UNIT), every_fn, data))
    got = check_unit(compile_text(cases["call target"]), TABLE_UNIT)[TABLE_FN]
    expect(9, "the mutation suite's call-target case for game/fn_8006CCA4.c: fails", got[0] is False, one(got))

    print(f"{9 - len(failures)} of 9 as required" + (f"; WRONG: {failures}" if failures else ""))
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
