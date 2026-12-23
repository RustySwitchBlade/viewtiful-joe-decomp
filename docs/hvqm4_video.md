# HVQM4 video initialization

The three setup functions, linked from `src/hvqm4/`:

| Function | Original size | Role |
| --- | --- | --- |
| `fn_801F40D8` | 0x24 | copy width, height and two sampling bytes into context |
| `fn_801F40FC` | 0x68 | calculate fixed work area plus three padded block tables |
| `fn_801F4164` | 0x6C4 | initialize three plane descriptors, work pointers and block borders |

`include/hvqm4_video.h` describes the observed layouts. Behavior is verified against
original PowerPC execution. **This code is CodeWarrior, not ProDG (see "Matching the codec" in
`docs/hvqm4_decode.md`).**
See the same file for the frame entry points, block-code expansion and the entropy/pixel helpers.

## Layout and size calculation

The context is 0xC bytes, inline at `MovieHandle + 0x78`:

| Offset | Field |
| --- | --- |
| 0x00 | pointer to allocated work area |
| 0x04 | width (`u16`) |
| 0x06 | height (`u16`) |
| 0x08 | horizontal sampling (`u8`) |
| 0x09 | vertical sampling (`u8`) |
| 0x0A | two reserved bytes, untouched |

The information-copy function leaves the work pointer and reserved bytes untouched.
Its input is six bytes: width, height, horizontal sampling, vertical sampling.

The size query calculates:

```c
w = width >> 2;
h = height >> 2;
cw = samplingX == 2 ? w >> 1 : w;
ch = samplingY == 2 ? h >> 1 : h;
size = 0x81A0 + 2 * ((w + 2) * (h + 2) + 2 * (cw + 2) * (ch + 2));
```

Chroma dimensions are halved independently, and only when the corresponding
sampling byte equals 2. The former mapping's unconditional half-size chroma formula
was incomplete. The initializer divides chroma block dimensions by `4 * sampling`
while its pixel dimensions use a shift of `sampling == 2`. Verified setup inputs
cover sampling values 1 and 2; other values are not asserted to describe valid
video. Separate size-query cases also use arbitrary byte-valued sampling flags.
Odd dimensions are truncated by these integer operations.

Each work area starts with three 0x38-byte `Hvqm4Plane` descriptors, at 0x00, 0x38
and 0x70. Their fields include pixel dimensions, block dimensions, padded dimensions,
four block offsets, four pixel offsets, and per-plane sampling shifts/steps.

The offsets are `{0, paddedWidth, paddedWidth + 1, 1}` for block entries and
`{0, width * 4, width * 4 + 4, 4}` for pixels. The two steps are `2 >> shiftX`
and `2 >> shiftY`; their product is also stored. Reserved bytes in the descriptors
are preserved.

## Work pointers and borders

After the descriptors, most of the fixed 0x81A0-byte area is left untouched.
The initializer writes these pointer slots, each relative to the work base:

| Slots | Target offset |
| --- | --- |
| 0x60E8, 0x60FC, 0x6110 | 0x00A8 |
| 0x6124, 0x6138, 0x614C, 0x61C4, 0x61D8 | 0x10B0 |
| 0x6160, 0x6174, 0x6188 | 0x20B8 |
| 0x619C, 0x61B0 | 0x30C0 |
| 0x621C, 0x6230 | 0x40C8 |
| 0x6244, 0x6258 | 0x50D0 |

These slots are the table-pointer fields of the 0x14-byte Huffman stream states
described in `docs/hvqm4_decode.md`. Remaining unproven work fields stay opaque.
At 0x6260 it stores `width >= height`, including true for square
images. This selects the pair `{0x46, 0x26}` at 0x625C/0x625E; the other branch
stores `{0x26, 0x46}`. The purpose of those limits remains unproven.

Three `u16` block tables follow the fixed work area, packed back to back. Each
plane points to its table and to its first interior entry at
`table + paddedWidth + 1`. Every top/bottom row and left/right column entry becomes
`0x7FFF`. The interior stays untouched; this is not a full work-buffer clear.
The original writes each sentinel as separate `0x7F` and `0xFF` bytes, reflected in
the reconstruction. Its compiler unrolled the border loops by eight.

## Independent verification

> The comparison scripts for this page compiled drafts that no longer exist, and are not in this repository. The
> results below are from 2026-11-03.

The per-movie initializer does not initialize the global clamp/reciprocal tables.
The game does that separately through `fn_800E7838` / `fn_801F3EB4`. Frame tests
must run that setup too.

`tools/ppc_emulation.py` compiles candidates with a **native PowerPC GCC 12** `cc1`
and the project's assembler/linker. Unicorn executes both the resulting candidate
and the original function bytes as 32-bit big-endian PowerPC. This preserves actual
pointer sizes, field offsets and byte order without host-pointer conversions. The
modern compiler is for behavioral testing; it does not replace ProDG for matching.

On Debian, the `cpp-12-powerpc-linux-gnu` package contains `cc1`.
This extracts it into ignored build output; nothing is installed system-wide:

```sh
mkdir -p build/tools/native-gcc
(cd build/tools/native-gcc && apt-get download cpp-12-powerpc-linux-gnu)
(cd build/tools/native-gcc && dpkg-deb -x cpp-12-powerpc-linux-gnu_*.deb .)
python3 -m pip install --target build/wip/codec-deps unicorn
```

For a different native PowerPC compiler location, set `VJ_PPC_CC1` to its `cc1`
executable. The tested compiler was GCC 12.2.0, with Unicorn 2.1.4.

**17,452 initializer comparisons and 18,452 size-query comparisons passed.** These
include every width/height pair from 0 through 63 in all four supported sampling
combinations, 1,000 seeded larger geometries, typical movie resolutions, portrait,
landscape and square dimensions, maximum 16-bit single-axis extents, and 1,000
additional size queries with arbitrary 16-bit dimensions and sampling bytes.
Every original instruction was covered:
9/9 for the copy, 26/26 for the size query, 433/433 for initialization.

Comparisons include the entire context and allocated work area, reserved bytes,
untouched table interiors, and guard regions before and after the allocation.

## Movie heap comparison

The same native compiler/emulator helper also checked a draft of the allocator.
It executes the game's original sort, comparator, heap initializer and free routine,
without substituting callbacks. The candidate allocator and original allocator run
through the same requests and frees. Every return value, full heap contents and
surrounding guards are compared after each operation. Cases cover rounding,
exhaustion, freed gaps, fragmentation, and isolated size-alignment overflow. This
establishes the draft's behavior; the matching source is `src/game/fn_800E8E18.c`.
The final run passed **21,250 allocation/free operations**, including 6,140
successful and 9,019 unsuccessful allocations, with **66/66** allocator instructions
covered. The original draft required no semantic changes.
