#!/usr/bin/env python3
"""Infer translation-unit (source file) boundaries in the ProDG-built game code.

GCC 2.95 stores each distinct string literal once per
translation unit, and lays out each unit's .rodata contiguously in link order. So when the
same string appears at two .rodata addresses, the functions using each copy must be
in different TUs, which forces a TU boundary somewhere between them.

This collects those forced boundaries and reports the window each one must fall in.

Usage: python3 tools/tu_finder.py [--json out.json]
Requires a prior `ninja` run (reads build/GVJE08/asm and config/GVJE08/symbols.txt).
"""
import argparse
import glob
import json
import re
import struct
from collections import defaultdict
from pathlib import Path

import game


def load_dol():
    d = game.DOL.read_bytes()
    offs = struct.unpack(">18I", d[0:0x48])
    addrs = struct.unpack(">18I", d[0x48:0x90])
    sizes = struct.unpack(">18I", d[0x90:0xD8])

    def read(addr: int, n: int) -> bytes:
        for o, a, s in zip(offs, addrs, sizes):
            if s and a <= addr < a + s:
                return d[o + addr - a : o + addr - a + n]
        return b""

    return read


def load_symbols():
    syms = {}
    for line in game.SYMBOLS.read_text().splitlines():
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-F]+);", line)
        if m:
            syms[m.group(1)] = int(m.group(3), 16)
    return syms


def function_refs(syms):
    """{function address: (name, [(rodata address, instruction mnemonic)])} in text order."""
    funcs = {}
    for path in glob.glob(str(game.BUILT / "asm/**/*.s"), recursive=True):
        cur = None
        for line in open(path):
            if line.startswith(".fn "):
                cur = line.split()[1].rstrip(",")
                continue
            if not line.startswith("/*") or cur is None:
                continue
            addr = int(line[3:11], 16)
            if not game.GAME_CODE[0] <= addr < game.GAME_CODE[1]:
                continue
            entry = funcs.setdefault(cur, [addr, []])
            entry[0] = min(entry[0], addr)
            m = re.search(r"\t(\w+)\s.*?(\w+)(?:\+(0x[0-9A-Fa-f]+))?@l\b", line)
            if m and m.group(2) in syms:
                target = syms[m.group(2)] + (int(m.group(3), 16) if m.group(3) else 0)
                if game.RODATA[0] <= target < game.RODATA[1]:
                    entry[1].append((target, m.group(1)))
    return sorted((a, name, refs) for name, (a, refs) in funcs.items())


def constant_value(read, addr: int, mnemonic: str):
    """Value key for a referenced string literal, or None.

    Only strings count: ProDG's GCC pools float/double literals per *function*
    (verified by compiling a test file), so duplicate floats say nothing about TUs.
    """
    if mnemonic == "addi":  # address taken: treat printable NUL-terminated data as a string
        raw = read(addr, 256)
        end = raw.find(b"\0")
        s = raw[:end] if end > 0 else b""
        if len(s) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
            return ("str", s)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", help="write boundary windows to this file")
    args = ap.parse_args()

    read = load_dol()
    funcs = function_refs(load_symbols())
    index = {}
    users = defaultdict(set)  # rodata address -> function indices
    by_value = defaultdict(set)  # value key -> rodata addresses
    for i, (faddr, name, refs) in enumerate(funcs):
        index[faddr] = i
        for target, mnem in refs:
            key = constant_value(read, target, mnem)
            if key:
                users[target].add(i)
                by_value[key].add(target)

    # Each duplicated constant forces a boundary in (last user of copy A, first user of copy B]
    intervals = []
    for key, addrs in by_value.items():
        addrs = sorted(addrs)
        for a, b in zip(addrs, addrs[1:]):
            lo, hi = max(users[a]), min(users[b])
            if lo < hi:
                intervals.append((lo + 1, hi, key))
    # Minimal set of boundaries stabbing every interval; keep each boundary's feasible window
    intervals.sort(key=lambda t: t[1])
    windows = []
    for lo, hi, key in intervals:
        if windows and windows[-1][0] <= hi and lo <= windows[-1][1]:
            w = windows[-1]
            windows[-1] = (max(w[0], lo), min(w[1], hi))
        else:
            windows.append((lo, hi))

    print(f"game functions: {len(funcs)}")
    print(f"duplicated constants: {sum(len(a) > 1 for a in by_value.values())}, forced intervals: {len(intervals)}")
    print(f"minimum TU boundaries: {len(windows)} (=> at least {len(windows) + 1} game source files)")
    exact = sum(1 for lo, hi in windows if lo == hi)
    print(f"boundaries pinned to an exact function: {exact}")
    if args.json:
        out = [
            {"first_possible": f"{funcs[lo][0]:#010x}", "last_possible": f"{funcs[hi][0]:#010x}",
             "functions_in_window": hi - lo + 1}
            for lo, hi in windows
        ]
        Path(args.json).write_text(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
