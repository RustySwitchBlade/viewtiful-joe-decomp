"""Native PowerPC compilation and original-code emulation for behavioral comparisons.

Uses a modern native cross compiler, not the game's ProDG compiler. Passing a
comparison here does not establish instruction matching or link eligibility.
See docs/hvqm4_video.md for the local compiler setup.
"""
import os
import struct
import subprocess
from pathlib import Path

import game
import strict_check

try:
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
    from unicorn import ppc_const as ppc
except ImportError:
    raise SystemExit("Install the Python unicorn package to run this comparison.")

ROOT = Path(__file__).resolve().parents[1]
CC1 = ROOT / "build/tools/native-gcc/usr/lib/gcc-cross/powerpc-linux-gnu/12/cc1"
STACK, STOP = 0x09000000, 0x09100000


def regions(segments):
    """Merge page ranges before mapping ELF or DOL segments that share a page."""
    result = []
    for start, size in sorted((a & ~0xFFF, ((a + n + 0xFFF) & ~0xFFF) - (a & ~0xFFF))
                              for a, n in segments if n):
        if result and start <= result[-1][1]:
            result[-1] = (result[-1][0], max(result[-1][1], start + size))
        else:
            result.append((start, start + size))
    return result


class Image:
    def __init__(self, path):
        elf = strict_check.Elf(path)
        self.symbols = {s["name"]: s["value"] for s in elf.symbols if s["shndx"]}
        data = path.read_bytes()
        phoff = struct.unpack_from(">I", data, 28)[0]
        stride, count = struct.unpack_from(">HH", data, 42)
        self.segments = []
        for i in range(count):
            kind, offset, address, _, size, memory, _, _ = struct.unpack_from(">8I", data, phoff + i * stride)
            if kind == 1:
                self.segments.append((address, memory, data[offset:offset + size]))


def compile_sources(sources, directory, entry, definitions=(), text_address=0x01000000):
    compiler = Path(os.environ.get("VJ_PPC_CC1", CC1))
    if not compiler.is_file():
        raise SystemExit("Native PowerPC cc1 is missing; see docs/hvqm4_video.md.")
    objects = []
    for i, source in enumerate(sources):
        assembly, obj = directory / f"source{i}.s", directory / f"source{i}.o"
        subprocess.run([str(compiler), "-quiet", "-O2", "-std=gnu89", "-ffreestanding",
                        "-fno-builtin", "-fno-stack-protector", "-fno-tree-loop-distribute-patterns",
                        "-fno-asynchronous-unwind-tables", "-fno-pic", "-msdata=none", "-mcpu=750",
                        "-m32", "-mbig-endian", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                        str(source), "-o", str(assembly)], check=True)
        subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-as"), "-mgekko", "-mbig",
                        str(assembly), "-o", str(obj)], check=True)
        objects.append(str(obj))
    output = directory / "candidate.elf"
    subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-ld"), f"-Ttext=0x{text_address:X}",
                    f"-Tdata=0x{text_address + 0x200000:X}", "-e", entry, *objects,
                    *(f"--defsym={name}=0x{address:X}" for name, address in definitions),
                    "-o", str(output)], check=True)
    return Image(output)


class Machine:
    def __init__(self, image=None, coverage=()):
        self.uc = Uc(UC_ARCH_PPC, UC_MODE_32 | UC_MODE_BIG_ENDIAN)
        dol = strict_check.dol()
        with game.DOL.open("rb") as original:
            header = original.read(0xE0)
        bss_address, bss_size = struct.unpack_from(">II", header, 0xD8)
        memory = [(address, len(data)) for address, data in dol.segments]
        memory.append((bss_address, bss_size))
        for start, end in regions(memory):
            self.uc.mem_map(start, end - start)
        for address, data in dol.segments:
            self.uc.mem_write(address, data)
        if image:
            for start, end in regions((address, size) for address, size, _ in image.segments):
                self.uc.mem_map(start, end - start)
            for address, _, data in image.segments:
                self.uc.mem_write(address, data)
        self.uc.mem_map(STACK, 0x10000)
        self.uc.mem_map(STOP, 0x1000)
        # __start (0x80003108..0x80003114) establishes these small-data bases.
        self.uc.reg_write(ppc.UC_PPC_REG_2, game.SDA2_BASE)
        self.uc.reg_write(ppc.UC_PPC_REG_13, game.SDA_BASE)
        self.covered = set()
        for start, size in coverage:
            self.uc.hook_add(UC_HOOK_CODE, self._cover, begin=start, end=start + size - 1)

    def _cover(self, uc, address, size, data):
        self.covered.add(address)

    def run(self, entry, arguments, limit=1000000):
        # 32-bit integer/pointer words only: r3..r10, then caller SP+8, SP+12, ...
        # This is the layout observed in fn_801F20A8's two incoming stack loads.
        arguments = tuple(value & 0xFFFFFFFF for value in arguments)
        extra = arguments[8:]
        if len(extra) * 4 > 0x1000 - 8:
            raise ValueError("Stack arguments exceed the mapped caller frame")
        stack_pointer = STACK + 0xF000
        if extra:
            self.uc.mem_write(stack_pointer + 8, struct.pack(f">{len(extra)}I", *extra))
        self.uc.reg_write(ppc.UC_PPC_REG_1, stack_pointer)
        for i in range(3, 11):
            value = arguments[i - 3] if i - 3 < len(arguments) else 0
            self.uc.reg_write(getattr(ppc, f"UC_PPC_REG_{i}"), value)
        self.uc.reg_write(ppc.UC_PPC_REG_LR, STOP)
        self.uc.emu_start(entry, STOP, count=limit)
        if self.uc.reg_read(ppc.UC_PPC_REG_PC) != STOP:
            raise AssertionError(f"0x{entry:08X} exceeded its instruction limit")
        return self.uc.reg_read(ppc.UC_PPC_REG_3)
