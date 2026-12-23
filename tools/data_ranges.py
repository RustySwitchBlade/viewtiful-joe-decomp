#!/usr/bin/env python3
"""Work out where a compiled unit's data sections live in the original DOL.

When compiled code references "offset X into this unit's .data", the original
instruction at the same place references a real address A, so the unit's .data
starts at A - X. Every such reference must agree on the start; the compiled
section's size gives the end.

Usage: python3 tools/data_ranges.py <unit> [<unit>...]   (e.g. dolphin/os/OSAlarm)
Prints splits.txt lines for each unit's data sections, or why they couldn't be placed.
"""
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

import game

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
DATA_SECTIONS = (".data", ".rodata", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")


def run(*args) -> str:
    return subprocess.run([OBJDUMP, *args], capture_output=True, text=True).stdout


def section_sizes(obj: Path):
    out = run("-h", obj)
    return {m.group(1): int(m.group(2), 16)
            for m in re.finditer(r"^\s*\d+\s+(\.\S+)\s+([0-9a-f]+)", out, re.M)}


def symbol_table(obj: Path):
    """name -> (section, value) for symbols defined in the object."""
    syms = {}
    for line in run("-t", obj).splitlines():
        m = re.match(r"([0-9a-f]{8}) .{7} (\S+)\s+[0-9a-f]{8}\s+(\S+)$", line)
        if m and m.group(2) != "*UND*":
            syms[m.group(3)] = (m.group(2), int(m.group(1), 16))
    return syms


def function_starts(obj: Path):
    """Sorted [(offset, name)] of .text functions."""
    funcs = []
    for line in run("-t", obj).splitlines():
        m = re.match(r"([0-9a-f]{8}) .{6}F \.text\s+[0-9a-f]{8}\s+(\S+)$", line)
        if m:
            funcs.append((int(m.group(1), 16), m.group(2)))
    return sorted(funcs)


def text_relocs(obj: Path):
    """(function, offset in function) -> (symbol, addend). The compiled object can contain
    functions the original linker stripped, so whole-section offsets don't line up."""
    funcs = function_starts(obj)
    out = {}
    for (section, offset), target in relocs(obj).items():
        if section != ".text":
            continue
        owner = [f for f in funcs if f[0] <= offset]
        if owner:
            start, name = owner[-1]
            out[(re.sub(r"_[0-9A-F]{8}$", "", name), offset - start)] = target
    return out


def relocs(obj: Path):
    """(section, offset) -> (symbol, addend)"""
    section, out = None, {}
    for line in run("-r", obj).splitlines():
        if m := re.match(r"RELOCATION RECORDS FOR \[(\S+)\]", line):
            section = m.group(1)
        elif m := re.match(r"([0-9a-f]{8}) \S+\s+(\S+?)(?:([+-])0x([0-9a-f]+))?$", line):
            addend = int(m.group(4), 16) * (-1 if m.group(3) == "-" else 1) if m.group(4) else 0
            # Key by instruction: mwcc puts 16-bit relocs at offset+2, dtk at the instruction
            offset = int(m.group(1), 16)
            out[(section, offset & ~3 if section == ".text" else offset)] = (m.group(2), addend)
    return out


def known_addresses():
    addrs = {}
    for line in game.SYMBOLS.read_text().splitlines():
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-F]+);", line)
        if m:
            addrs[m.group(1)] = (m.group(2), int(m.group(3), 16))
    return addrs


def previous_end(unit: str, sec: str):
    """End of `sec` in the last unit before `unit` in splits.txt (link order) that has one."""
    end = None
    for block in game.SPLITS.read_text().split("\n\n"):
        if block.startswith(f"{unit}.c:"):
            return end
        if m := re.search(rf"^\t{re.escape(sec)}\s+start:0x[0-9A-F]+ end:0x([0-9A-F]+)", block, re.M):
            end = int(m.group(1), 16)
    return None


def place(unit: str, addrs):
    built = game.BUILT / "src" / f"{unit}.o"
    orig = game.BUILT / "obj" / f"{unit}.o"
    sizes = section_sizes(built)
    syms = symbol_table(built)
    want = {s: n for s, n in sizes.items() if s in DATA_SECTIONS and n}
    starts = defaultdict(set)
    orig_relocs = text_relocs(orig)
    for key, (sym, addend) in text_relocs(built).items():
        if sym in want:  # section symbol: offset is the addend
            sec, off = sym, addend
        elif sym in syms and syms[sym][0] in want:
            sec, off = syms[sym][0], syms[sym][1] + addend
        else:
            continue
        if key not in orig_relocs:
            continue
        osym, oadd = orig_relocs[key]
        if osym in addrs:
            osec, oaddr = addrs[osym]
        elif (m := re.match(r"(.+)_([0-9A-F]{8})$", osym)) and m.group(1) in addrs:
            # dtk suffixes local symbols with their address to keep them unique
            osec, oaddr = addrs[m.group(1)][0], int(m.group(2), 16)
        else:
            continue
        starts[sec].add((osec, oaddr + oadd - off))
    lines, problems = [], []
    for sec, size in want.items():
        cands = starts.get(sec, set())
        if not cands and sec not in (".bss", ".sbss", ".sbss2"):
            # Nothing kept references it: fall back to finding its contents, if they're unique
            import find_data
            found, _ = find_data.search(unit, sec)
            if len(found) > 1:  # ambiguous: take the one right after the previous unit's section
                prev = previous_end(unit, sec)
                found = [a for a in found if prev is not None and prev <= a < (prev + 7) & ~7 or a == prev]
            if len(found) == 1:
                cands = {(sec, found[0])}
        if len(cands) != 1:
            problems.append(f"{sec}: {'no references' if not cands else f'conflicting starts {sorted(cands)}'}")
            continue
        osec, start = next(iter(cands))
        lines.append((start, f"\t{osec:<11} start:0x{start:08X} end:0x{start + size:08X}"))
    return [l for _, l in sorted(lines)], problems


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    addrs = known_addresses()
    for unit in sys.argv[1:]:
        lines, problems = place(unit, addrs)
        print(f"{unit}.c:")
        for l in lines:
            print(l)
        for p in problems:
            print(f"\t# unresolved {p}")


if __name__ == "__main__":
    main()


def data_symbols(unit: str, addrs):
    """symbols.txt lines for a compiled unit's data objects, at their original addresses."""
    built = game.BUILT / "src" / f"{unit}.o"
    lines, _ = place(unit, addrs)
    starts = {}
    for l in lines:
        m = re.match(r"\t(\S+)\s+start:0x([0-9A-F]+)", l)
        starts[m.group(1)] = int(m.group(2), 16)
    out = []
    for line in run("-t", built).splitlines():
        m = re.match(r"([0-9a-f]{8}) (.).{5}O (\S+)\s+([0-9a-f]{8})\s+(\S+)$", line)
        if not m or m.group(3) not in starts or m.group(5).startswith("..."):
            continue
        scope = "global" if m.group(2) == "g" else "local"
        addr = starts[m.group(3)] + int(m.group(1), 16)
        out.append((addr, m.group(5), m.group(3), int(m.group(4), 16), scope))
    return out
