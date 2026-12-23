#!/usr/bin/env python3
"""Compare the C in this folder with the original instructions, which a small interpreter runs. NOT part of the
matching build; needs gcc and orig/GVJE08/sys/main.dol. Exits non-zero if any result differs.

  python3 equivalents/test_equivalents.py [CASES]
"""
import ctypes
import random
import struct
import subprocess
import sys
import tempfile
from fractions import Fraction
from pathlib import Path

HERE = Path(__file__).resolve().parent
DOL = (HERE.parent / "orig/GVJE08/sys/main.dol").read_bytes()
HEAD = struct.unpack(">54I", DOL[:216])


def word(address):
    for offset, base, size in zip(HEAD[:18], HEAD[18:36], HEAD[36:54]):
        if base <= address < base + size:
            return struct.unpack_from(">I", DOL, offset + address - base)[0]
    raise SystemExit(f"{address:08X} is not in main.dol")


def single(x):
    """An exact number rounded once to a 32-bit float (to nearest, ties to even)."""
    if x == 0:
        return Fraction(0)
    e = 0
    a = abs(x)
    while a >= 1 << 24:
        a /= 2
        e += 1
    while a < 1 << 23:
        a *= 2
        e -= 1
    n = a.numerator // a.denominator
    rest = a - n
    if rest > Fraction(1, 2) or (rest == Fraction(1, 2) and n & 1):
        n += 1
    return (1 if x > 0 else -1) * Fraction(n) * Fraction(2) ** e


def signed(value, bits):
    return value - (1 << bits) if value >> (bits - 1) & 1 else value


class Cpu:
    """Just the instructions these functions use. A paired register is a list of two exact numbers."""

    def __init__(self, memory):
        self.r, self.f, self.gqr, self.m = [0] * 32, [[Fraction(0)] * 2 for _ in range(32)], [0] * 8, memory

    def load(self, at, gqr, i):
        kind, shift = self.gqr[gqr] >> 16 & 7, signed(self.gqr[gqr] >> 24 & 63, 6)
        if kind == 0:
            return Fraction(struct.unpack_from(">f", self.m, at + 4 * i)[0])
        assert kind == 7, kind
        return Fraction(struct.unpack_from(">h", self.m, at + 2 * i)[0]) / Fraction(2) ** shift

    def store(self, at, gqr, i, x):
        kind, shift = self.gqr[gqr] & 7, signed(self.gqr[gqr] >> 8 & 63, 6)
        assert kind == 7, kind
        x = x * Fraction(2) ** shift
        n = -32768 if x < -32768 else 32767 if x > 32767 else int(x)  # int() cuts the fraction off
        struct.pack_into(">h", self.m, at + 2 * i, n)

    def run(self, pc):
        count = 0
        while True:
            w = word(pc)
            pc += 4
            count += 1
            op, d, a, b, c = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31
            if w == 0x4E800020:  # blr
                return count
            if op in (56, 57, 60, 61):  # psq_l, psq_lu, psq_st, psq_stu
                one, gqr, at = w >> 15 & 1, w >> 12 & 7, self.r[a] + signed(w & 0xFFF, 12)
                if op < 60:
                    self.f[d] = [self.load(at, gqr, 0), Fraction(1) if one else self.load(at, gqr, 1)]
                else:
                    for i in range(1 if one else 2):
                        self.store(at, gqr, i, self.f[d][i])
                if op & 1:
                    self.r[a] = at
            elif op == 4 and w >> 1 & 31 in (14, 15):  # ps_madds0, ps_madds1
                k = self.f[c][w >> 1 & 1]
                self.f[d] = [single(self.f[a][i] * k + self.f[b][i]) for i in (0, 1)]
            elif op == 31 and w >> 1 & 0x3FF == 467:  # mtspr
                spr = (w >> 16 & 31) | (w >> 11 & 31) << 5
                assert 912 <= spr < 920, spr
                self.gqr[spr - 912] = self.r[d]
            else:
                raise SystemExit(f"{pc - 4:08X}: {w:08X} is not handled")


def main():
    cases = int(sys.argv[1]) if len(sys.argv) > 1 else 20000
    rng = random.Random(1)
    with tempfile.TemporaryDirectory() as td:
        lib = Path(td) / "eq.so"
        subprocess.run(["gcc", "-O2", "-Wall", "-Werror", "-shared", "-fPIC", str(HERE / "vertex_transform.c"), "-o", str(lib), "-lm"], check=True)
        c = ctypes.CDLL(str(lib))
        wrong = limited = 0
        for _ in range(cases):
            shift = rng.randrange(0, 16)
            fmt = shift << 8 | shift << 24 | 0x00070007  # as fn_801A6B70 builds it
            size = rng.choice((0.3, 0.3, 0.3, 0.3, 1.0, 100.0))  # the larger ones reach the 16-bit limit
            m = [struct.unpack("f", struct.pack("f", rng.uniform(-size, size) * (1 if i < 9 else 8192 / 2 ** shift)))[0] for i in range(12)]
            v = [rng.choice((rng.randrange(-32768, 32768), rng.randrange(-300, 300), 0, -32768, 32767)) for _ in range(3)]
            memory = bytearray(struct.pack(">12f3hH3hH", *m, *v, 0, 0, 0, 0, 0))
            cpu = Cpu(memory)
            cpu.r[3] = fmt
            assert cpu.run(0x801A5588) == 2
            cpu.r[3:6] = 0, 48, 56
            assert cpu.run(0x801A5590) == 19
            want = struct.unpack_from(">3h", memory, 56)
            out = (ctypes.c_short * 3)()
            c.setVertexFormat(ctypes.c_uint(fmt))
            c.transformVertex((ctypes.c_float * 12)(*m), (ctypes.c_short * 3)(*v), out)
            limited += any(abs(x) >= 32767 for x in want)
            if tuple(out) != want:
                wrong += 1
                if wrong <= 5:
                    print("differs:", fmt, m, v, "original", want, "C", tuple(out))
    print(f"{cases} vertices, {limited} of them hitting the 16-bit limit: {cases - wrong} the same, {wrong} different")
    sys.exit(1 if wrong else 0)


if __name__ == "__main__":
    main()
