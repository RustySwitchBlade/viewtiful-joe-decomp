#!/usr/bin/env python3
"""Post-compile fixups for an mwcc object, in place. Used by configure.py object options.

section=align (option `section_align`): mwcc aligns every small-data section to 8, but some of
the game's SDK objects started a section 4 mod 8 (e.g. dsp_task's .sbss), which mwld would pad.
mwld reads the alignment from the section header and from the section symbol's entry in mwcc's
.comment section (a 0x2C-byte header, then 8 bytes per symbol: u32 alignment, u8 visibility,
u8 active flags, u16 padding); both are set.

--keep-data (option `keep_data`): mwld strips unreferenced data along with the functions that
used it, but the game's linker kept it (string literals and float constants of stripped
functions). This marks every local data object force-active (active flag 0x08 in .comment).

--prodg: the object comes from ProDG; only section headers are patched.

Usage: patch_object.py <obj.o> [<section>=<align> ...] [--keep-data] [--prodg]
"""
import struct
import sys

DATA_SECTIONS = {".data", ".rodata", ".sdata", ".sdata2"}
FORCE_ACTIVE = 0x08


def main() -> None:
    path, args = sys.argv[1], sys.argv[2:]
    keep_data = "--keep-data" in args
    wanted = dict(a.split("=") for a in args if "=" in a)
    data = bytearray(open(path, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        sys.exit(f"{path}: expected a 32-bit big-endian ELF")
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    strtab, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 0x10)
    headers, names, align_by_index = {}, {}, {}
    for i in range(shnum):
        sh = shoff + i * shentsize
        name_off, = struct.unpack_from(">I", data, sh)
        name = data[strtab + name_off:data.index(b"\0", strtab + name_off)].decode()
        headers[name], names[i] = sh, name
        if name in wanted:
            struct.pack_into(">I", data, sh + 0x20, int(wanted[name], 0))
            align_by_index[i] = int(wanted[name], 0)
    if missing := set(wanted) - set(headers):
        sys.exit(f"{path}: no section {', '.join(sorted(missing))}")
    symtab, symsize = struct.unpack_from(">II", data, headers[".symtab"] + 0x10)
    if "--prodg" in args:
        # ProDG (GCC) objects have no mwcc .comment table; the section header is enough.
        if keep_data:
            sys.exit(f"{path}: --keep-data needs an mwcc object")
        open(path, "wb").write(data)
        return
    comment = struct.unpack_from(">I", data, headers[".comment"] + 0x10)[0]
    for i in range(symsize // 16):
        info, _, shndx = struct.unpack_from(">BBH", data, symtab + i * 16 + 12)
        entry = comment + 0x2C + i * 8
        if info & 0xF == 3 and shndx in align_by_index:  # STT_SECTION
            struct.pack_into(">I", data, entry, align_by_index[shndx])
        if keep_data and info == 0x01 and names.get(shndx) in DATA_SECTIONS:  # local STT_OBJECT
            data[entry + 5] |= FORCE_ACTIVE
    open(path, "wb").write(data)


if __name__ == "__main__":
    main()
