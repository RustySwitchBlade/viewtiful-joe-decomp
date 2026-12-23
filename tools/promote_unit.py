#!/usr/bin/env python3
"""Try to link a code-matching unit as Matching, keeping the change only if main.dol still matches.

For each unit (e.g. dolphin/os/OSAlarm):
  1. place its data sections (tools/data_ranges.py) and add them to splits.txt,
     extending section ends over zero padding up to 8- or 4-byte alignment
  2. declare its data symbols at their original addresses
  3. mark it Matching in configure.py
  4. repair dtk split errors caused by stale auto-generated placeholders
  5. name symbols the linker reports undefined (tools/resolve_undefined.py)
  6. build: keep the unit if main.dol matches, otherwise put the config files back as they were

Usage: python3 tools/promote_unit.py [--commit] <unit> [<unit>...]
--commit also commits each unit that links to git. Exits non-zero if a unit was skipped.
"""
import os
import re
import resource
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import data_ranges  # noqa: E402
import decomp  # noqa: E402
import game  # noqa: E402

SPLITS = game.SPLITS
SYMBOLS = game.SYMBOLS
CONFIGURE = game.CONFIGURE
TRACKED = [SPLITS, SYMBOLS, CONFIGURE]
ENV = {**os.environ, "NO_COLOR": "1"}


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (6_000_000_000,) * 2)


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, env=ENV, preexec_fn=limit, **kw)


def read_dol():
    d = game.DOL.read_bytes()
    offs, addrs, sizes = (struct.unpack(">18I", d[i:i + 0x48]) for i in (0, 0x48, 0x90))

    def read(addr, n):
        for o, a, s in zip(offs, addrs, sizes):
            if s and a <= addr < a + s:
                return d[o + addr - a:o + addr - a + n]
        return bytes(n)  # .bss/.sbss: no file data, always zero

    return read


def add_ranges(unit, lines):
    read = read_dol()
    out = []
    for l in lines:
        m = re.match(r"\t(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", l)
        sec, start, end = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        for align in (8, 4):  # sections are 8-byte aligned; prefer that when it's all padding
            aligned = (end + align - 1) & ~(align - 1)
            if aligned != end and not any(read(end, aligned - end)):
                end = aligned
                break
        out.append(f"\t{sec:<11} start:0x{start:08X} end:0x{end:08X}")
    s = SPLITS.read_text()
    for l in out:  # give zero padding before an 8-aligned start to the previous unit's section
        m = re.match(r"\t(\S+)\s+start:0x([0-9A-F]+)", l)
        sec, start = m.group(1), int(m.group(2), 16)
        prev = data_ranges.previous_end(unit, sec)
        if prev is not None and prev < start < prev + 8 and not any(read(prev, start - prev)):
            s = s.replace(f"end:0x{prev:08X}", f"end:0x{start:08X}", 1) if s.count(f"end:0x{prev:08X}") == 1 else s
    i = s.index(f"{unit}.c:\n")
    j = s.index("\n", s.index(".text", i))
    SPLITS.write_text(s[:j] + "\n" + "\n".join(out) + s[j:])


def declare_symbols(unit):
    lines = SYMBOLS.read_text().splitlines()
    by_addr, names = {}, set()
    for i, l in enumerate(lines):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-F]+);", l)
        if m:
            by_addr.setdefault(int(m.group(3), 16), []).append(i)
            names.add(m.group(1))
    drop, new = set(), []
    for addr, name, sec, size, scope in data_ranges.data_symbols(unit, data_ranges.known_addresses()):
        idx = by_addr.get(addr, [])
        placeholders = [i for i in idx if lines[i].startswith(("lbl_", "fn_"))]
        if idx and not placeholders:
            continue  # already has a real name
        if name.startswith("@"):
            name = f"lit_{addr:08X}"
        elif name in names:
            name = f"{name}_{addr:08X}"
        drop.update(placeholders)
        names.add(name)
        new.append(f"{name} = {sec}:0x{addr:08X}; // type:object size:0x{size:X} scope:{scope}")
    SYMBOLS.write_text("\n".join(l for i, l in enumerate(lines) if i not in drop) + "\n" + "\n".join(new) + "\n")


def repair_split():
    removed = set()
    for _ in range(40):
        r = run([ROOT / "build/tools/dtk", "dol", "split", f"config/{game.VERSION}/config.yml", f"build/{game.VERSION}"])
        if r.returncode == 0:
            return True, ""
        out = r.stdout + r.stderr
        cands = [c for c in re.findall(r"(?:within symbol '|[Ss]ymbol )(lbl_[0-9A-F]{8})", out) if c not in removed]
        if not cands:
            return False, out.strip().splitlines()[-1]
        removed.add(cands[0])
        lines = SYMBOLS.read_text().splitlines()
        SYMBOLS.write_text("\n".join(l for l in lines if not l.startswith(cands[0] + " = ")) + "\n")
    return False, "too many split repairs"


def build_and_resolve():
    for _ in range(10):
        out = run(["ninja"]).stdout
        if "main.dol: OK" in out:
            return True, ""
        missing = sorted(set(re.findall(r"undefined: '([^']+)'", out)))
        if not missing:
            return False, next((l for l in out.splitlines() if "FAILED" in l or "did NOT match" in l), "build failed")
        res = run([sys.executable, ROOT / "tools/resolve_undefined.py", *missing]).stdout
        lines = SYMBOLS.read_text().splitlines()
        index = {l.split(" = ")[0]: i for i, l in enumerate(lines) if " = " in l}
        progressed = False
        for line in res.splitlines():
            name, _, ph = line.partition(" -> ")
            if ph in index and name not in index:
                l = lines[index[ph]].replace(ph + " = ", name + " = ", 1).replace("scope:local", "scope:global")
                lines[index[ph]] = l if "scope:" in l else l + " scope:global"
                progressed = True
        SYMBOLS.write_text("\n".join(lines) + "\n")
        if not progressed:
            return False, f"unresolved: {', '.join(missing)}"
    return False, "too many link rounds"


def promote(unit):
    lines, problems = data_ranges.place(unit, data_ranges.known_addresses())
    if problems:
        return False, "; ".join(problems)
    if lines:
        add_ranges(unit, lines)
        declare_symbols(unit)
    c = CONFIGURE.read_text()
    marked = c.replace(f'Object(NonMatching, "{unit}.c"', f'Object(Matching, "{unit}.c"')
    if marked == c:
        return False, "not NonMatching in configure.py"
    CONFIGURE.write_text(marked)
    ok, why = repair_split()
    if not ok:
        return False, f"split: {why}"
    return build_and_resolve()


def commit(unit):
    paths = [*TRACKED, ROOT / "src" / f"{unit}.c"]
    subprocess.run(["git", "add", *paths], cwd=ROOT, check=True)
    subprocess.run(["git", "commit", "-q", "-m", f"Link {unit}.c as Matching\n\n"
                    "Data ranges and symbols placed by tools/promote_unit.py.", "--", *paths], cwd=ROOT, check=True)


def main():
    units = [arg for arg in sys.argv[1:] if arg != "--commit"]
    if not units or units[0].startswith("-"):
        sys.exit(__doc__)
    if "--commit" in sys.argv:
        decomp.require_clean_config()
    skipped = 0
    for unit in units:
        before = {path: path.read_text() for path in TRACKED}
        try:
            ok, why = promote(unit)
        except BaseException:
            restore(before)
            raise
        if not ok:
            restore(before)
            skipped += 1
            print(f"SKIP  {unit}: {why}", flush=True)
            continue
        if "--commit" in sys.argv:
            commit(unit)
        print(f"OK    {unit}", flush=True)
    if skipped:
        run(["ninja"])  # the last build was of a config that's gone
    sys.exit(1 if skipped else 0)


def restore(before):
    for path, text in before.items():
        path.write_text(text)


if __name__ == "__main__":
    main()
