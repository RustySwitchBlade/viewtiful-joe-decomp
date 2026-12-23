#!/usr/bin/env python3
"""Prove tools/strict_check.py catches mistakes, by breaking linked functions on purpose.

  python3 tools/test_strict_check.py [EVERY_NTH_UNIT]

Each linked source gets one mistake at a time: the wrong call target, the wrong global, a wrong
float constant, or a statement moved into an `if`, which changes where a branch lands. Only cases
where the instruction comparison still can't see any difference count, since those are the ones
it would have reported as a match. Exits non-zero if the strict check misses any.
"""
import ast
import os
import random
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import strict_check


def mutations(fn, text, rng, functions, data):
    """(kind, broken source) for each kind of mistake this source allows."""
    called = [n for n in dict.fromkeys(re.findall(r"\b(fn_[0-9A-F]{8})\(", text)) if n != fn]
    if called:
        other = rng.choice(functions)
        if other not in text:
            yield "call target", re.sub(rf"\b{called[0]}\b", other, text)
    names = list(dict.fromkeys(re.findall(r"\b(lbl_[0-9A-F]{8})\b", text)))
    if names:
        other = rng.choice(data)
        if other not in text:
            yield "global", re.sub(rf"\b{names[0]}\b", other, text)
    floats = re.search(r"(?<![\w.])(\d+\.\d*(?:e-?\d+)?)f\b", text)
    if floats:
        yield "constant", text[:floats.start(1)] + repr(float(floats.group(1)) + 1.5) + text[floats.end(1):]
    moved = re.search(r"^( +)\}\n\1(?!return|\}|break|case|default|goto)(\S[^\n]*;)\n", text, re.M)
    if moved:
        pad, statement = moved.group(1), moved.group(2)
        yield "branch structure", text[:moved.start()] + f"{pad}    {statement}\n{pad}}}\n" + text[moved.end():]


# A compiler under wibo now and then goes to sleep for good (11 of 859,028 logged
# starts by 2026-12-05; two of them froze runs of this suite that day).
# A normal compile takes under two seconds. Past this limit the run stops with an error. It does
# not skip the case: a finished run must not be one that quietly left something out.
COMPILE_TIMEOUT = 300


class CompilerHung(BaseException):
    """compile_object's compiler gave no result within COMPILE_TIMEOUT seconds.

    Not an Exception on purpose, so that no `except Exception` can turn a hang into a skipped case.
    """


def compile_object(source):
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        try:
            subprocess.run([decomp.BUILD / "tools/wibo", decomp.PRODG / "ngccc.exe", *decomp.CFLAGS, "-c", source, "-o", obj],
                           capture_output=True, cwd=td, env={**os.environ, "SN_NGC_PATH": str(decomp.PRODG), "TMPDIR": td},
                           timeout=COMPILE_TIMEOUT)
        except subprocess.TimeoutExpired:
            raise CompilerHung(f"the compiler gave no result after {COMPILE_TIMEOUT} s: {source}") from None
        return strict_check.Elf(obj)


def contents(elf):
    """What the link would see: loaded sections and relocations, with symbols resolved to names."""
    sections = [elf.section_data(i) for i, s in enumerate(elf.sections) if s["flags"] & 2]
    relocs = {k: [(o, t, elf.symbols[y]["name"], a) for o, t, y, a in v] for k, v in elf.relocs.items()}
    return sections, relocs


PRODG, CFLAGS = decomp.PRODG, decomp.CFLAGS


def use_toolchain_of(unit):
    """Point decomp's compiler and flags at the ones configure.py gives this unit."""
    line = re.search(rf'Object\(\w+, "{re.escape(unit)}".*', (ROOT / "configure.py").read_text()).group()
    version = re.search(r'mw_version="([^"]+)"', line)
    extra = re.search(r"extra_cflags=(\[[^\]]*\])", line)
    decomp.PRODG = ROOT / "build/compilers" / version.group(1) if version else PRODG
    decomp.CFLAGS = [*CFLAGS, *(ast.literal_eval(extra.group(1)) if extra else [])]


def test_unit(job):
    unit, fns, functions, data = job
    use_toolchain_of(unit)
    rng = random.Random(unit)
    source = (ROOT / "src" / unit).read_text()
    outcomes = []
    fn = fns[0]
    original = compile_object(ROOT / "src" / unit)
    linked = contents(original)
    # The object lists every function; main()'s pattern for the source skips one that follows an empty function.
    fns = [x["name"] for x in original.symbols if x["type"] == 2 and x["shndx"] not in (strict_check.SHN_UNDEF, strict_check.SHN_COMMON)
           and x["name"] in strict_check.symbols().by_name]
    for kind, text in mutations(fn, source, rng, functions, data):
        with tempfile.TemporaryDirectory() as td:
            path = Path(td) / "x.c"
            path.write_text(text)
            try:
                same = all([x[0] for x in decomp.compiled(name, ROOT / "src" / unit)] == [x[0] for x in decomp.compiled(name, path)]
                           for name in fns)
            except (SystemExit, Exception):
                continue
            if not same:
                continue  # the old comparison sees this one
            # It's a linked unit, so its own data ranges aren't overlaps.
            elf = compile_object(path)
            if contents(elf) == linked:
                continue  # for example, a constant in a macro nothing uses
            found = any(not strict_check.check_function(elf, name, unit=unit).ok for name in fns)
            outcomes.append((kind, found, unit))
    return outcomes


def test_unit_retrying(job):
    """The compiler freezes now and then under wibo, for no reason in the source; the same unit works the next time."""
    for attempt in range(5):
        try:
            return test_unit(job)
        except (CompilerHung, decomp.CompilerHung):
            if attempt == 4:
                raise


def main():
    if sys.argv[1:] and not sys.argv[1].isdigit():
        sys.exit(__doc__)
    step = int(sys.argv[1]) if len(sys.argv) > 1 else 1
    table = strict_check.symbols()
    functions = [n for n, e in table.by_name.items() if n.startswith("fn_") and e[0] == ".text"]
    data = [n for n, e in table.by_name.items() if n.startswith("lbl_") and e[0] in (".rodata", ".data", ".bss")]
    jobs = []
    units = sorted({u for r in strict_check.unit_ranges().values() for _, _, u in r if u.startswith("game/")})
    for unit in units[::step]:
        text = (ROOT / "src" / unit).read_text()
        fns = [n for n in re.findall(r"^[\w *]*?\b(fn_[0-9A-F]{8})\([^;]*\{$", text, re.M) if n in table.by_name]
        if fns:
            jobs.append((unit, fns, functions, data))
    totals, caught, missed = {}, {}, []
    with ProcessPoolExecutor(max_workers=4) as pool:
        for outcomes in pool.map(test_unit_retrying, jobs, chunksize=8):
            for kind, found, unit in outcomes:
                totals[kind] = totals.get(kind, 0) + 1
                caught[kind] = caught.get(kind, 0) + found
                if not found:
                    missed.append((kind, unit))
    print(f"{len(jobs)} units. Mistakes the instruction comparison can't see, and how many the strict check caught:")
    for kind in sorted(totals):
        print(f"  {kind:<18} {caught[kind]} of {totals[kind]}")
    for kind, unit in missed[:20]:
        print(f"  MISSED {kind}: {unit}")
    sys.exit(1 if missed else 0)


if __name__ == "__main__":
    main()
