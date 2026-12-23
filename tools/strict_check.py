#!/usr/bin/env python3
"""Compare compiled functions against the original bytes in main.dol, without linking.

  python3 tools/strict_check.py FN FILE.c       check one function from a source file
  python3 tools/strict_check.py --linked        check every function in the built game objects

`decomp.py check` compares disassembly with relocated operands and branch targets removed, so it
can't see a wrong constant, call target, global or branch destination. This applies each object's
relocations against config/GVJE08/symbols.txt and compares the result with the original words:

  - every instruction word, including call targets, branch destinations and global addresses
  - constants the unit owns: their bytes, order and the address they would have to live at
  - addresses the unit keeps in its own data, such as a table of functions: where each one points
  - whether that address can work: alignment, not overlapping another unit, not splitting a symbol

The link is still the final proof, but a function that passes here should only fail it through
something outside the unit.
"""
import re
import struct
import sys
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import game

R_ADDR32, R_ADDR16, R_LO, R_HI, R_HA, R_REL24, R_REL14, R_REL14_T, R_REL14_N, R_SDA21 = 1, 3, 4, 5, 6, 10, 11, 12, 13, 109
RELOC_NAMES = {R_ADDR32: "ADDR32", R_ADDR16: "ADDR16", R_LO: "LO", R_HI: "HI", R_HA: "HA", R_REL24: "REL24",
               R_REL14: "REL14", R_REL14_T: "REL14", R_REL14_N: "REL14", R_SDA21: "SDA21"}
SHN_UNDEF, SHN_COMMON = 0, 0xFFF2
SHT_NOBITS = 8
_dol = None
_symbols = None
_units = None
# Hardware registers that game code refers to by name. They are not in main.dol, so they
# are not in symbols.txt. Adding an entry changes what counts as a match: owner approval.
ABSOLUTE = {"GXWGFifo": 0xCC008000}


def absolute_address(name):
    address = ABSOLUTE.get(name)
    if address is not None and dol().read(address, 1) is not None:
        raise ValueError(f"{name}: 0x{address:08X} is inside main.dol; ABSOLUTE is for hardware only")
    return address


class Dol:
    def __init__(self, path):
        data = path.read_bytes()
        offsets = struct.unpack(">18I", data[0:0x48])
        addresses = struct.unpack(">18I", data[0x48:0x90])
        sizes = struct.unpack(">18I", data[0x90:0xD8])
        self.segments = [(a, data[o:o + s]) for o, a, s in zip(offsets, addresses, sizes) if s]
        self.bss = struct.unpack(">II", data[0xD8:0xE0])  # start and size of the memory the loader clears

    def read(self, address, size):
        for start, content in self.segments:
            if start <= address and address + size <= start + len(content):
                return content[address - start:address - start + size]
        return None

    def uninitialized(self, address, size):
        """Is this range memory the loader clears, with none of it loaded from the file?"""
        start, length = self.bss
        if not (start <= address and address + size <= start + length):
            return False
        return not any(s < address + size and address < s + len(content) for s, content in self.segments)


class Symbols:
    def __init__(self, path):
        self.by_name = {}
        self.objects = []
        pattern = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-F]+);(?: // (.*))?$")
        for line in path.read_text().splitlines():
            m = pattern.match(line)
            if not m:
                continue
            size = re.search(r"size:0x([0-9A-F]+)", m.group(4) or "")
            entry = (m.group(2), int(m.group(3), 16), int(size.group(1), 16) if size else 0)
            self.by_name[m.group(1)] = entry
            self.objects.append((entry[1], entry[2], m.group(1), entry[0]))
        self.objects.sort()

    def name_at(self, address):
        """A readable name for an address."""
        low, high = 0, len(self.objects)
        while low < high:
            mid = (low + high) // 2
            if self.objects[mid][0] <= address:
                low = mid + 1
            else:
                high = mid
        if low:
            start, size, name, _ = self.objects[low - 1]
            if address == start:
                return name
            if address < start + max(size, 4):
                return f"{name}+0x{address - start:X}"
        return f"0x{address:08X}"


def dol():
    global _dol
    if _dol is None:
        _dol = Dol(game.DOL)
    return _dol


def symbols():
    global _symbols
    if _symbols is None:
        _symbols = Symbols(game.SYMBOLS)
    return _symbols


def unit_ranges():
    """{section: [(start, end, unit)]} from splits.txt."""
    global _units
    if _units is None:
        _units = {}
        unit = None
        for line in game.SPLITS.read_text().splitlines():
            if line and not line.startswith(("\t", " ")) and line.endswith(":"):
                unit = line[:-1]
            m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
            if m and unit and unit != "Sections":
                _units.setdefault(m.group(1), []).append((int(m.group(2), 16), int(m.group(3), 16), unit))
    return _units


def unit_at(section, address):
    """The unit whose range in splits.txt covers an address, or None."""
    return next((unit for start, end, unit in unit_ranges().get(section, ()) if start <= address < end), None)


def forget_units():
    """splits.txt changed, so its ranges have to be read again."""
    global _units
    _units = None


class Elf:
    """Just enough of a 32-bit big-endian relocatable object."""

    def __init__(self, path):
        self.data = Path(path).read_bytes()
        d = self.data
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise ValueError(f"{path}: not a 32-bit big-endian ELF")
        shoff = struct.unpack_from(">I", d, 0x20)[0]
        entsize, count, names = struct.unpack_from(">HHH", d, 0x2E)
        raw = [struct.unpack_from(">10I", d, shoff + i * entsize) for i in range(count)]
        table = raw[names]
        strings = d[table[4]:table[4] + table[5]]
        self.sections = []
        for s in raw:
            end = strings.index(b"\0", s[0])
            self.sections.append({"name": strings[s[0]:end].decode(), "type": s[1], "flags": s[2], "offset": s[4],
                                  "size": s[5], "link": s[6], "info": s[7], "align": s[8]})
        self.symbols = []
        self.relocs = {}
        for i, s in enumerate(self.sections):
            if s["type"] == 2:  # SYMTAB
                text = self.sections[s["link"]]
                for k in range(s["size"] // 16):
                    name, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", d, s["offset"] + k * 16)
                    begin = text["offset"] + name
                    self.symbols.append({"name": d[begin:d.index(b"\0", begin)].decode(), "value": value, "size": size,
                                         "bind": info >> 4, "type": info & 15, "shndx": shndx})
        for s in self.sections:
            if s["type"] == 4:  # RELA
                entries = []
                for k in range(s["size"] // 12):
                    offset, info, addend = struct.unpack_from(">IIi", d, s["offset"] + k * 12)
                    entries.append((offset, info & 0xFF, info >> 8, addend))
                self.relocs[s["info"]] = entries

    def section_data(self, index):
        s = self.sections[index]
        if s["type"] == SHT_NOBITS:
            return None
        return self.data[s["offset"]:s["offset"] + s["size"]]

    def section_named(self, name):
        for i, s in enumerate(self.sections):
            if s["name"] == name:
                return i
        return None


@dataclass
class Result:
    ok: bool = True
    problems: list = field(default_factory=list)
    placement: dict = field(default_factory=dict)  # section name -> (start, end) the unit's data must occupy
    section_align: dict = field(default_factory=dict)  # section name -> alignment the object has to be given

    def add(self, text):
        self.ok = False
        self.problems.append(text)


def sign16(value):
    return value - 0x10000 if value & 0x8000 else value


def describe(address, text_base, size):
    if text_base <= address < text_base + size:
        return f"+0x{address - text_base:X}"
    return symbols().name_at(address)


def check_function(elf, fn, result=None, placement=True, unit=None):
    """Verify fn in a parsed object. Returns a Result. `unit` is the object's own name in splits.txt
    when it is already placed, so that its own range doesn't count as an overlap. By default that's
    the unit fn is linked from, if there is one."""
    result = result or Result()
    table = symbols()
    entry = table.by_name.get(fn)
    if entry is None:
        result.add(f"{fn} is not in symbols.txt")
        return result
    section, address, size = entry
    unit = unit or unit_at(section, address)
    found = next((s for s in elf.symbols if s["name"] == fn and s["shndx"] not in (SHN_UNDEF, SHN_COMMON)), None)
    if found is None:
        result.add(f"{fn} is not defined in the object")
        return result
    if found["size"] != size:
        result.add(f"size is 0x{found['size']:X} bytes, the original is 0x{size:X}")
        return result
    text_index = found["shndx"]
    code = elf.section_data(text_index)[found["value"]:found["value"] + size]
    original = dol().read(address, size)
    if original is None:
        result.add(f"0x{address:08X} isn't in main.dol")
        return result
    text_base = address - found["value"]  # where the unit's text starts, if the unit is contiguous
    relocs = {}
    for offset, kind, sym, addend in elf.relocs.get(text_index, ()):
        if found["value"] <= offset < found["value"] + size:
            relocs[(offset & ~3) - found["value"]] = (kind, sym, addend)
    # Addresses of things the unit defines itself are only known by where the original points.
    pools = {}

    def external_address(sym):
        # Data the unit defines isn't external, even when it has a name: its bytes have to be compared.
        symbol = elf.symbols[sym]
        if symbol["shndx"] in (SHN_UNDEF, SHN_COMMON) and symbol["name"] in table.by_name:
            return table.by_name[symbol["name"]][1]
        if symbol["shndx"] == SHN_UNDEF and symbol["name"] not in table.by_name:
            return absolute_address(symbol["name"])
        return None

    def stored_address(sym, addend):
        # An address the unit keeps in its data. A named symbol, the unit's own or not, is where
        # symbols.txt has it; code of this function's section is where this function's text puts it.
        # Anything else depends on where the unit's data goes, which check_pool works out.
        symbol = elf.symbols[sym]
        base = external_address(sym)
        if base is not None:
            return base + addend
        if symbol["shndx"] not in (SHN_UNDEF, SHN_COMMON) and symbol["name"] in table.by_name:
            return table.by_name[symbol["name"]][1] + addend
        if symbol["shndx"] == text_index:
            return text_base + symbol["value"] + addend
        return None

    for at in range(0, size, 4):
        c = struct.unpack_from(">I", code, at)[0]
        o = struct.unpack_from(">I", original, at)[0]
        here = address + at
        where = f"+0x{at:X}"
        if at not in relocs:
            if c != o:
                result.add(f"{where}: instruction is {c:08X}, the original is {o:08X}")
            continue
        kind, sym, addend = relocs[at]
        symbol = elf.symbols[sym]
        section = symbol["shndx"]
        target_name = symbol["name"] or elf.sections[section]["name"]
        if kind in (R_REL24, R_REL14, R_REL14_T, R_REL14_N):
            mask = 0x03FFFFFC if kind == R_REL24 else 0x0000FFFC
            if (c ^ o) & ~mask:
                result.add(f"{where}: instruction is {c:08X}, the original is {o:08X}")
                continue
            field_value = o & mask
            if kind == R_REL24:
                field_value = field_value - 0x04000000 if field_value & 0x02000000 else field_value
            else:
                field_value = sign16(field_value)
            actual = here + field_value
            if section == text_index:
                wanted = text_base + symbol["value"] + addend
            else:
                base = external_address(sym)
                if base is None:
                    result.add(f"{where}: calls {target_name}, which isn't in symbols.txt")
                    continue
                wanted = base + addend
            if wanted != actual:
                is_call = kind == R_REL24 and c & 1
                label = "calls" if is_call else "branches to"
                result.add(f"{where}: {label} {describe(wanted, address, size)}, the original goes to {describe(actual, address, size)}")
            continue
        if kind in (R_HA, R_HI, R_LO, R_ADDR16):
            if (c ^ o) & 0xFFFF0000:
                result.add(f"{where}: instruction is {c:08X}, the original is {o:08X}")
                continue
            base = external_address(sym)
            if base is None and section == SHN_COMMON:
                result.add(f"{where}: refers to {target_name}, which the unit leaves to the linker to place and symbols.txt doesn't list")
                continue
            if base is None:
                pools.setdefault(section, []).append((where, kind, symbol["value"] + addend, o & 0xFFFF, target_name))
                continue
            value = base + addend
            wanted = {R_HA: ((value + 0x8000) >> 16) & 0xFFFF, R_HI: value >> 16, R_LO: value & 0xFFFF, R_ADDR16: value & 0xFFFF}[kind]
            if wanted != o & 0xFFFF:
                result.add(f"{where}: refers to {symbols().name_at(value)}, which doesn't fit the original's 0x{o & 0xFFFF:04X}")
            continue
        if kind == R_SDA21:
            if (c ^ o) & 0xFFE00000:
                result.add(f"{where}: instruction is {c:08X}, the original is {o:08X}")
                continue
            actual = game.SDA_BASE + sign16(o & 0xFFFF)
            base = external_address(sym)
            if base is None and section == SHN_COMMON:
                result.add(f"{where}: refers to {target_name}, which the unit leaves to the linker to place and symbols.txt doesn't list")
                continue
            if base is None:
                pools.setdefault(section, []).append((where, R_SDA21, symbol["value"] + addend, actual, target_name))
                continue
            if base + addend != actual:
                result.add(f"{where}: refers to {symbols().name_at(base + addend)}, the original uses {symbols().name_at(actual)}")
            continue
        result.add(f"{where}: relocation type {kind} against {target_name} can't be checked")
    # A named object in the unit says where its section belongs, whether or not this function uses it.
    named = {}
    for symbol in elf.symbols:
        section = symbol["shndx"]
        if symbol["type"] == 1 and section not in (SHN_UNDEF, SHN_COMMON) and symbol["name"] in table.by_name:
            named.setdefault(section, []).append((symbol["name"], table.by_name[symbol["name"]][1] - symbol["value"]))
    for section in sorted(set(pools) | set(named)):
        check_pool(elf, section, pools.get(section, []), result, placement, unit, named.get(section, []), stored_address)
    # With one function in the unit, data it doesn't use has nowhere to go, and would shift what follows.
    if sum(s["type"] == 2 and s["shndx"] == text_index for s in elf.symbols) == 1:
        for index, info in enumerate(elf.sections):
            if info["flags"] & 2 and not info["flags"] & 4 and info["size"] and elf.section_data(index) is not None:
                if index not in pools and index not in named:
                    result.add(f"{info['name']}: the unit defines 0x{info['size']:X} bytes here that nothing refers to")
    return result


def check_pool(elf, section, uses, result, placement, unit=None, named=(), stored_address=None):
    """Constants the unit owns: work out where the original keeps them, then compare the bytes."""
    info = elf.sections[section]
    name = info["name"]
    highs = {}
    bases = {}
    for where, kind, offset, value, _ in uses:
        if kind == R_HA:
            highs.setdefault(offset, value)
    all_highs = set(highs.values())
    for where, kind, offset, value, _ in uses:
        if kind == R_SDA21:
            bases[value - offset] = bases.get(value - offset, 0) + 1
        elif kind in (R_LO, R_ADDR16):
            candidates = [highs[offset]] if offset in highs else list(all_highs)
            for high in candidates:
                base = ((high << 16) + sign16(value) - offset) & 0xFFFFFFFF
                bases[base] = bases.get(base, 0) + 1
    for _, implied in named:
        bases[implied] = bases.get(implied, 0) + 1
    if not bases:
        result.add(f"{name}: can't tell where the original keeps these constants")
        return
    base = max(bases, key=bases.get)
    for symbol, implied in named:
        if implied != base:
            result.add(f"{name}: {symbol} would be at {base + (table_address(symbol) - implied):08X}, but symbols.txt has it at {table_address(symbol):08X}")
    for where, kind, offset, value, target in uses:
        address = (base + offset) & 0xFFFFFFFF
        wanted = {R_HA: ((address + 0x8000) >> 16) & 0xFFFF, R_LO: address & 0xFFFF, R_ADDR16: address & 0xFFFF, R_SDA21: address}.get(kind)
        if wanted is None or wanted != value:
            result.add(f"{where}: {name}+0x{offset:X} would be at {address:08X}, which doesn't fit the original's reference: "
                       "the constants are in a different order or belong to another pool")
    previous = result.placement.get(name)
    size = info["size"]
    if previous and previous[0] != base:
        result.add(f"{name}: functions in this unit disagree on where its data starts ({previous[0]:08X} and {base:08X})")
    result.placement[name] = (base, base + size)
    if info["type"] == SHT_NOBITS:
        # There are no bytes to compare, but the address still has to be somewhere such data can live.
        if not dol().uninitialized(base, size):
            result.add(f"{name}: 0x{base:08X}+0x{size:X} isn't in main.dol's uninitialized data")
        return
    data = elf.section_data(section)
    original = dol().read(base, size)
    if original is None:
        result.add(f"{name}: 0x{base:08X}+0x{size:X} isn't in main.dol")
        return
    relocated = set()
    for offset, kind, sym, addend in elf.relocs.get(section, ()):
        relocated.update(range(offset & ~3, (offset & ~3) + 4))
        if not info["flags"] & 4:  # in code these are instructions, which each function's own check compares
            check_stored(elf, section, base, original, (offset, kind, sym, addend), stored_address, result)
    for at in range(0, size, 4):
        if at in relocated:
            continue
        if data[at:at + 4] != original[at:at + 4]:
            result.add(f"{name}+0x{at:X}: constant is {describe_value(data[at:at + 4])}, the original at {base + at:08X} is "
                       f"{describe_value(original[at:at + 4])}")
    if placement:
        check_placement(name, base, size, info["align"], result, unit)


def check_stored(elf, section, base, original, reloc, stored_address, result):
    """A word of the unit's data that the linker fills with an address, such as an entry of a table
    of functions: the original's word at the same place must be that address."""
    name = elf.sections[section]["name"]
    offset, kind, sym, addend = reloc
    symbol = elf.symbols[sym]
    index = symbol["shndx"]
    target = symbol["name"] or (elf.sections[index]["name"] if index < len(elf.sections) else f"section {index}")
    if kind != R_ADDR32 or offset % 4:
        result.add(f"{name}+0x{offset:X}: relocation type {kind} against {target} in data can't be checked")
        return
    wanted = stored_address(sym, addend) if stored_address else None
    if wanted is None and index == section:
        wanted = base + symbol["value"] + addend
    if wanted is None and index not in (SHN_UNDEF, SHN_COMMON) and index < len(elf.sections):
        placed = result.placement.get(elf.sections[index]["name"])
        if placed:
            wanted = placed[0] + symbol["value"] + addend
    if wanted is None:
        result.add(f"{name}+0x{offset:X}: holds the address of {target}, which can't be placed")
        return
    wanted &= 0xFFFFFFFF
    actual = struct.unpack_from(">I", original, offset)[0]
    if wanted != actual:
        result.add(f"{name}+0x{offset:X}: holds the address of {symbols().name_at(wanted)}, the original at "
                   f"{base + offset:08X} holds {symbols().name_at(actual)}")


def table_address(name):
    return symbols().by_name[name][1]


def describe_value(raw):
    if len(raw) == 4:
        value = struct.unpack(">f", raw)[0]
        return f"{raw.hex()} ({value:g})"
    return raw.hex()


def check_placement(name, base, size, align, result, own_unit=None):
    """Can the unit's data really occupy this range? Reports what would break the link."""
    end = base + size
    if align and base % align:
        result.add(f"{name}: must start at {base:08X}, but the section is {align}-aligned; needs a neighbour in the same unit")
    for start, sym_size, symbol, section in symbols().objects:
        if section != name or not sym_size:
            continue
        if start < base < start + sym_size:
            result.add(f"{name}: starts at {base:08X}, inside {symbol} ({start:08X}+0x{sym_size:X}); split the symbol first")
        if start < end < start + sym_size:
            # dtk sizes a pool's last constant with its padding, and a split can't cut a symbol.
            tail = dol().read(end, start + sym_size - end)
            if tail is not None and not any(tail):
                end = start + sym_size
            else:
                result.add(f"{name}: ends at {end:08X}, inside {symbol} ({start:08X}+0x{sym_size:X}), whose rest isn't padding")
    result.placement[name] = (base, end)
    for start, stop, unit in unit_ranges().get(name, ()):
        if unit != own_unit and start < end and base < stop:
            result.add(f"{name}: {base:08X}..{end:08X} overlaps {unit} ({start:08X}..{stop:08X})")
            break
    # Sections are laid out back to back, so where this one lands depends on what really ends before it.
    if base % 8 == 0 and (align or 0) < 8 and dol().read(base - 4, 4) == b"\0\0\0\0" and padding_dropped(name, base):
        result.section_align[name] = 8


def padding_dropped(section, base):
    """Is the zero word before base missing from the link? Then this object must align itself or
    land 4 bytes early. dtk drops padding that belongs to no symbol, and a C unit whose split was
    extended over its pool's padding doesn't actually contain that padding."""
    if not symbol_covering(section, base - 4):
        return True
    for start, stop, unit in unit_ranges().get(section, ()):
        if stop == base and unit.startswith(f"{game.GAME_UNITS}/"):
            path = (game.BUILT / "src" / unit).with_suffix(".o")
            if path.exists():
                elf = Elf(path)
                index = elf.section_named(section)
                return index is not None and start + elf.sections[index]["size"] < base
    return False


def symbol_covering(section, address):
    for start, size, symbol, kind in symbols().objects:
        if kind == section and start <= address < start + max(size, 1):
            return symbol
        if start > address:
            break
    return None


def verify_object(fn, path, placement=True):
    return check_function(Elf(path), fn, placement=placement)


def verify_source(fn, src, placement=True):
    """Compile with the real driver and verify. Returns a Result, or None if it doesn't compile."""
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        decomp.compile_source(src, obj, fn)
        if not obj.exists():
            return None
        return verify_object(fn, obj, placement)


def check_linked():
    """Every function in the built game objects must pass; a failure here is a bug in this checker."""
    total, bad = 0, 0
    units = sorted({unit for ranges in unit_ranges().values() for _, _, unit in ranges if unit.startswith(f"{game.GAME_UNITS}/")})
    for unit in units:
        path = (game.BUILT / "src" / unit).with_suffix(".o")
        if not path.exists():
            print(f"{unit}: not built")
            bad += 1
            continue
        elf = Elf(path)
        for s in elf.symbols:
            if s["type"] != 2 or s["shndx"] in (SHN_UNDEF, SHN_COMMON) or s["name"] not in symbols().by_name:
                continue
            total += 1
            result = check_function(elf, s["name"], unit=unit)
            if not result.ok:
                bad += 1
                print(f"{path.stem}: {s['name']}: {result.problems[0]} ({len(result.problems)} problems)")
    print(f"{total} functions checked, {bad} failed")
    return bad == 0


def main():
    if len(sys.argv) == 2 and sys.argv[1] == "--linked":
        sys.exit(0 if check_linked() else 1)
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    fn, src = sys.argv[1], Path(sys.argv[2]).resolve()
    result = verify_source(fn, src)
    if result is None:
        sys.exit(f"{fn}: doesn't compile")
    if result.ok:
        print(f"{fn}: MATCH, including targets and constants")
        for name, (start, end) in result.placement.items():
            print(f"  {name} goes at {start:08X}..{end:08X}")
        for name, value in result.section_align.items():
            print(f"  needs section_align={{\"{name}\": {value}}}")
        return
    for problem in result.problems:
        print(f"  {problem}")
    print(f"{fn}: {len(result.problems)} problems")
    sys.exit(1)


if __name__ == "__main__":
    main()
