#!/usr/bin/env python3
"""Verify register/stack argument delivery using native-cross-compiled PowerPC C.

Checks 4/8/10/12 scalar 32-bit arguments, including signed bit patterns and random
values. No floating-point, 64-bit or aggregate argument ABI support is claimed.

  PYTHONPATH=build/wip/codec-deps python3 tools/verify_ppc_arguments.py
"""
import random
import tempfile
from pathlib import Path

from ppc_emulation import Machine, compile_sources


def main():
    arities = (4, 8, 10, 12)
    with tempfile.TemporaryDirectory(prefix="vj-arguments-") as temp:
        directory = Path(temp)
        source = directory / "arguments.c"
        bodies = []
        for count in arities:
            params = ", ".join(f"u32 a{i}" for i in range(count))
            expression = " + ".join(f"a{i} * {2 * i + 1}U" for i in range(count))
            bodies.append(f"u32 arguments{count}({params}) {{ return {expression}; }}")
        source.write_text('#include "types.h"\n' + "\n".join(bodies))
        image = compile_sources([source], directory, "arguments4")
        machine = Machine(image=image)
        rng = random.Random(0x801F20A8)
        cases = 0
        for count in arities:
            vectors = [[0] * count, [0xFFFFFFFF] * count,
                       [i * 0x01234567 for i in range(count)],
                       [-1 if i % 2 else -0x80000000 for i in range(count)]]
            vectors += [[rng.randrange(-0x80000000, 0x80000000) for _ in range(count)]
                        for _ in range(128)]
            for values in vectors:
                expected = sum((value & 0xFFFFFFFF) * (2 * i + 1)
                               for i, value in enumerate(values)) & 0xFFFFFFFF
                actual = machine.run(image.symbols[f"arguments{count}"], values)
                if actual != expected:
                    raise AssertionError(f"{count} arguments: want {expected:08X}, got {actual:08X}")
                cases += 1
        print(f"{cases} cases passed across 4/8/10/12 arguments, including register and stack delivery.")


if __name__ == "__main__":
    main()
