#!/usr/bin/env python3
"""Post-link fixup emulating how ProDG's linker resolves small-data relocations.

ProDG addresses all small data (.sdata, .sbss, .sdata2) through r13, while mwld always
uses r2 for .sdata2. With _SDA2_BASE_ pinned to _SDA_BASE_ in the linker script the
offsets already match, so only the base register needs swapping. The original game has
no r2-based loads/stores at all, so every one mwld emits came from such a relocation.

Usage: prodg_sda_fixup.py <in.elf> <out.elf>
"""
import struct
import sys

# D-form instructions whose rA field is a base register: addi, integer/float loads & stores
D_FORM_OPCODES = {14} | set(range(32, 56))
SHF_EXECINSTR = 0x4


def main() -> None:
    src, dst = sys.argv[1], sys.argv[2]
    data = bytearray(open(src, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        sys.exit(f"{src}: expected a 32-bit big-endian ELF")
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    patched = 0
    for i in range(shnum):
        sh = shoff + i * shentsize
        sh_type, sh_flags, _addr, offset, size = struct.unpack_from(">IIIII", data, sh + 4)
        if sh_type != 1 or not sh_flags & SHF_EXECINSTR:  # PROGBITS code sections only
            continue
        for pos in range(offset, offset + size - 3, 4):
            ins, = struct.unpack_from(">I", data, pos)
            if ins >> 26 in D_FORM_OPCODES and (ins >> 16) & 31 == 2:
                struct.pack_into(">I", data, pos, (ins & ~(31 << 16)) | (13 << 16))
                patched += 1
    open(dst, "wb").write(data)
    print(f"prodg_sda_fixup: rebased {patched} r2 accesses onto r13")


if __name__ == "__main__":
    main()
