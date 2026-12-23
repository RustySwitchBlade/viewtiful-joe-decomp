#!/usr/bin/env python3
"""Compare the audio reconstruction with the original function running in Unicorn.

Requires host gcc, the user's original main.dol, and the Python unicorn package.
No original code or lookup tables are copied into tracked files. This verifies
behavior, not ProDG instruction matching or link placement.

  python3 tools/verify_hvqm4_audio.py [--exhaustive] [--random 2000] [--disc game.iso]
"""
import argparse
import ctypes as ct
import random
import struct
import subprocess
import tempfile
from pathlib import Path

import strict_check

try:
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
    from unicorn import ppc_const as ppc
except ImportError:
    raise SystemExit("Install the Python unicorn package to run this comparison.")

ROOT = Path(__file__).resolve().parents[1]
FUNCTION, FUNCTION_SIZE = 0x801F5128, 0x42C
DELTAS, INDICES = 0x80256EA0, 0x802579C0
SOURCE, OUTPUT, STATE, STACK, STOP = 0x100000, 0x200000, 0x300000, 0x400000, 0x500000


class State(ct.Structure):
    _fields_ = [
        ("source", ct.c_void_p), ("output", ct.c_void_p),
        ("predictor", ct.c_int16), ("reservedA", ct.c_uint8),
        ("stepIndex", ct.c_uint8), ("reservedC", ct.c_uint32),
        ("ringBegin", ct.c_void_p), ("ringEnd", ct.c_void_p),
        ("source2", ct.c_void_p), ("output2", ct.c_void_p),
        ("predictor2", ct.c_int16), ("reserved22", ct.c_uint8),
        ("stepIndex2", ct.c_uint8),
    ]


def compile_source(directory, source):
    delta = struct.unpack(">712i", strict_check.dol().read(DELTAS, 0xB20))
    indices = strict_check.dol().read(INDICES, 0x2C8)
    tables = directory / "tables.c"
    tables.write_text('#include "types.h"\n' +
                      "const s32 lbl_80256EA0[89][8] = {\n" +
                      ",\n".join("{" + ",".join(map(str, delta[i:i + 8])) + "}"
                                 for i in range(0, 712, 8)) + "};\n" +
                      "const u8 lbl_802579C0[89][8] = {\n" +
                      ",\n".join("{" + ",".join(map(str, indices[i:i + 8])) + "}"
                                 for i in range(0, 712, 8)) + "};\n")
    # Check the real 32-bit layout without requiring 32-bit host runtime libraries.
    layout = directory / "layout.c"
    offsets = {"source": 0, "output": 4, "predictor": 8, "stepIndex": 11,
               "reservedC": 12, "ringBegin": 16, "ringEnd": 20,
               "source2": 24, "output2": 28, "predictor2": 32, "stepIndex2": 35}
    layout.write_text('#include "hvqm4_audio.h"\n' +
                      'typedef char size_check[sizeof(Hvqm4AudioState) == 0x24 ? 1 : -1];\n' +
                      "\n".join(f'typedef char check_{name}[__builtin_offsetof(Hvqm4AudioState, {name})'
                                f' == {offset} ? 1 : -1];' for name, offset in offsets.items()))
    subprocess.run(["gcc", "-m32", "-std=gnu89", "-I", str(ROOT / "include"),
                    "-fsyntax-only", str(layout)], check=True)
    library = directory / "audio.so"
    subprocess.run(["gcc", "-shared", "-fPIC", "-O2", "-Wall", "-Wextra", "-Werror",
                    "-I", str(ROOT / "include"), str(source), str(tables), "-o", str(library)], check=True)
    lib = ct.CDLL(str(library))
    decode = lib.fn_801F5128
    decode.argtypes = [ct.c_void_p, ct.c_void_p, ct.c_int32, ct.c_uint32, ct.c_uint32,
                       ct.POINTER(State)]
    decode.restype = None
    return lib, decode


class Comparison:
    def __init__(self, decode):
        self.decode = decode
        self.machine = Uc(UC_ARCH_PPC, UC_MODE_32 | UC_MODE_BIG_ENDIAN)
        for address in (STATE, STACK, STOP, 0x801F5000):
            self.machine.mem_map(address, 0x1000)
        for address in (SOURCE, OUTPUT):
            self.machine.mem_map(address, 0x10000)
        self.machine.mem_map(0x80256000, 0x2000)
        self.machine.mem_write(FUNCTION, strict_check.dol().read(FUNCTION, FUNCTION_SIZE))
        self.machine.mem_write(DELTAS, strict_check.dol().read(DELTAS, 0xB20))
        self.machine.mem_write(INDICES, strict_check.dol().read(INDICES, 0x2C8))
        self.covered = set()
        self.machine.hook_add(UC_HOOK_CODE, lambda uc, address, size, data: self.covered.add(address))
        self.cases = 0

    def check(self, packet, format, mode, samples, predictor, index, predictor2, index2,
              frames=7, cursor=0, null_source=False):
        """Compare every output word and all 0x24 state bytes, including untouched fields."""
        ring_start = 16
        ring_end = ring_start + frames * 2
        cursor = ring_start + (cursor % frames) * 2
        words = max(256, ring_end + 16)
        if words * 2 > 0x10000 or len(packet) > 0x10000:
            raise ValueError("Packet or ring exceeds the verification memory map")
        pcm = (ct.c_int16 * words)(*([0x5A5A] * words))
        src = (ct.c_uint8 * max(1, len(packet)))(*packet)
        src_base, pcm_base = ct.addressof(src), ct.addressof(pcm)
        native = State(src_base, pcm_base + cursor * 2, predictor, 0xAB, index, 0x12345678,
                       pcm_base + ring_start * 2, pcm_base + ring_end * 2,
                       src_base + 1, pcm_base + ring_start * 2, predictor2, 0xCD, index2)

        # Keep pointer conversion explicit: native pointers are 64-bit on the host.
        def serialize():
            return (struct.pack(">IIhBBI", native.source - src_base + SOURCE,
                                native.output - pcm_base + OUTPUT, native.predictor,
                                native.reservedA, native.stepIndex, native.reservedC) +
                    struct.pack(">IIIIhBB", native.ringBegin - pcm_base + OUTPUT,
                                native.ringEnd - pcm_base + OUTPUT,
                                native.source2 - src_base + SOURCE,
                                native.output2 - pcm_base + OUTPUT,
                                native.predictor2, native.reserved22, native.stepIndex2))

        uc = self.machine
        uc.mem_write(SOURCE, bytes(packet) or b"\0")
        uc.mem_write(OUTPUT, b"\x5A\x5A" * len(pcm))
        uc.mem_write(STATE, serialize())
        registers = {1: STACK + 0x800, 3: 0 if null_source else SOURCE,
                     4: OUTPUT + cursor * 2, 5: format & 0xFFFFFFFF,
                     6: mode, 7: samples, 8: STATE}
        for reg, value in registers.items():
            uc.reg_write(getattr(ppc, f"UC_PPC_REG_{reg}"), value)
        uc.reg_write(ppc.UC_PPC_REG_LR, STOP)
        uc.emu_start(FUNCTION, STOP, count=max(100000, samples * 96 + 1000))
        if uc.reg_read(ppc.UC_PPC_REG_PC) != STOP:
            raise AssertionError("Original decoder did not return within the instruction limit")
        self.decode(None if null_source else src_base, pcm_base + cursor * 2,
                    format, mode, samples, ct.byref(native))
        expected_pcm = struct.unpack(f">{words}h", uc.mem_read(OUTPUT, words * 2))
        if tuple(pcm) != expected_pcm:
            raise AssertionError(f"PCM mismatch in case {self.cases}: format={format}, mode={mode}, "
                                 f"samples={samples}, packet={bytes(packet).hex()}")
        expected_state = bytes(uc.mem_read(STATE, 0x24))
        if serialize() != expected_state:
            raise AssertionError(f"State mismatch in case {self.cases}: "
                                 f"want {expected_state.hex()}, got {serialize().hex()}")
        self.cases += 1
        return native.predictor, native.stepIndex, native.predictor2, native.stepIndex2


def verify_disc(comparison, path, block_limit):
    """Read the first two audio packets in several blocks of each on-disc movie."""
    with path.open("rb") as disc:
        header = disc.read(0x440)
        fst_offset, fst_size = struct.unpack_from(">II", header, 0x424)
        disc.seek(fst_offset)
        fst = disc.read(fst_size)
        count = struct.unpack_from(">I", fst, 8)[0]
        if count * 12 > len(fst):
            raise ValueError("Invalid GameCube filesystem table")
        names = fst[count * 12:]
        for i in range(1, count):
            name, begin, length = struct.unpack_from(">III", fst, i * 12)
            if name >> 24:
                continue
            start = name & 0xFFFFFF
            name = names[start:names.index(0, start)].decode("ascii")
            if not name.endswith(".h4m"):
                continue
            disc.seek(begin)
            header = disc.read(0x44)
            if not header.startswith(b"HVQM4 1.5"):
                raise ValueError(f"{name}: unsupported movie header")
            if struct.unpack_from(">I", header, 0x20)[0] == 0:
                continue
            format = header[0x3C]
            block_count = struct.unpack_from(">I", header, 0x18)[0]
            position = begin + struct.unpack_from(">I", header, 0x10)[0]
            packets = 0
            for _ in range(min(block_count, block_limit)):
                disc.seek(position)
                _, size, video, audio, _ = struct.unpack(">5I", disc.read(20))
                end = position + 20 + size
                if end > begin + length:
                    raise ValueError(f"{name}: block extends past end of movie")
                position += 20
                predictors = (0, 0, 0, 0)
                seen = 0
                for _ in range(video + audio):
                    disc.seek(position)
                    kind, mode, size = struct.unpack(">HHI", disc.read(8))
                    if size < 4 or position + 8 + size > end:
                        raise ValueError(f"{name}: invalid chunk size")
                    if kind != 1:
                        samples = struct.unpack(">I", disc.read(4))[0]
                        packet = disc.read(size - 4)
                        predictors = comparison.check(packet, format, mode, samples, *predictors,
                                                      frames=samples + 1)
                        seen += 1
                        packets += 1
                        if seen == 2:
                            break
                    position += 8 + size
                position = end
            print(f"{name}: {packets} original audio packets passed (header and continuation).")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=ROOT / "src/hvqm4/fn_801F5128.c")
    parser.add_argument("--random", type=int, default=2000)
    parser.add_argument("--exhaustive", action="store_true", help="test every byte at all 89 step indices")
    parser.add_argument("--disc", type=Path, help="also compare audio packets read directly from a GameCube ISO")
    parser.add_argument("--disc-blocks", type=int, default=4)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="vj-audio-") as temp:
        library, decode = compile_source(Path(temp), args.source)
        comparison = Comparison(decode)
        rng = random.Random(0x801F5128)
        for format in (2, 1):
            comparison.check(b"", format, 0, 0, -32768, 0, 32767, 88, null_source=True)
            comparison.check(b"", format, 0, 0, -32768, 0, 32767, 88)
            for predictor, packed in ((32767, 0x07), (-32768, 0x8F)):
                comparison.check([packed], format, 0, 1 if format == 2 else 2,
                                 predictor, 88, predictor, 88)
            for mode in (1, 3):
                for samples in (1, 2, 3, 16, 65):
                    for negative in (False, True):
                        header = ([0x80 if negative else 0x7F, 0x80 | 88] if mode == 1 else
                                  [0x80 if negative else 0x7F, 0xFF, 88])
                        packet = header * (2 if format == 2 else 1) + [0x7F, 0xF7, 0x88, 0] * 65
                        comparison.check(packet, format, mode, samples, 1, 0, -1, 0, frames=3, cursor=2)
        for _ in range(args.random):
            format = rng.choice((2, 0, 1, 3, -1, 255))
            mode = rng.choice((0, 1, 2, 3, 4, 0xFFFFFFFF))
            samples = rng.randrange(1 if mode in (1, 3) else 0, 260)
            packet = [rng.randrange(256) for _ in range(samples + 6)]
            if mode in (1, 3):
                for offset in ((1, 3) if mode == 1 else (2, 5))[:2 if format == 2 else 1]:
                    packet[offset] = rng.randrange(89) | (packet[offset] & 0x80 if mode == 1 else 0)
            comparison.check(packet, format, mode, samples, rng.randrange(-32768, 32768),
                             rng.randrange(89), rng.randrange(-32768, 32768), rng.randrange(89),
                             frames=rng.randrange(1, 32), cursor=rng.randrange(32))
        if args.exhaustive:
            for format in (1, 2):
                for index in range(89):
                    for packed in range(256):
                        predictor = (-32768, -1, 0, 32767)[packed % 4]
                        comparison.check([packed], format, 0, 1 if format == 2 else 2,
                                         predictor, index, -predictor - 1, 88 - index,
                                         frames=1)
        if args.disc:
            verify_disc(comparison, args.disc, args.disc_blocks)
        total = FUNCTION_SIZE // 4
        covered = len(comparison.covered)
        print(f"{comparison.cases:,} cases passed; PCM and every state byte agree with main.dol.")
        print(f"Original instruction coverage: {covered}/{total} ({covered / total:.1%}).")
        if covered != total:
            missing = sorted(set(range(FUNCTION, FUNCTION + FUNCTION_SIZE, 4)) - comparison.covered)
            raise SystemExit("Uncovered instructions: " + ", ".join(f"{address:08X}" for address in missing))


if __name__ == "__main__":
    main()
