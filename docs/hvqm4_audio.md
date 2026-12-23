# HVQM4 audio decoder (`fn_801F5128`)

Reconstructed from the original PowerPC function at `0x801F5128` (0x42C bytes),
2026-11-03. The observed state layout is `include/hvqm4_audio.h`. **Behavior is verified, and it now
matches byte for byte under CodeWarrior: `src/hvqm4/fn_801F5128.c` is the linked source.** This code isn't ProDG; see "Matching the codec" in `docs/hvqm4_decode.md`.

## Signature and caller

```c
void fn_801F5128(u8* source, s16* output, s32 format, u32 mode, u32 samples,
                 Hvqm4AudioState* state);
```

`fn_800E80D8` passes the compressed audio buffer at `handle + 0xF4`, the output
buffer at `+0xF8`, audio format at `+0x48`, packet mode at `+0xBA`, frame count at
`+0xC0`, and inline decoder state at `+0xC4`. This last argument is a struct pointer,
not a `void**` pointing to a separately allocated state object.

`samples` counts **stereo output frames**, each two `s16` values, even in mono mode.
`format == 2` decodes two channels; every other value follows the mono path and
duplicates each decoded value into both output words. A null `source` returns
without touching state or output.

## Packet headers

| Format | Mode | Header bytes | Per-channel fields |
| --- | --- | --- | --- |
| 2 | 1 | 4 | high predictor byte, combined low predictor bit / step index; twice |
| 2 | 3 | 6 | big-endian signed 16-bit predictor, 8-bit step index; twice |
| other | 1 | 2 | high predictor byte, combined low predictor bit / step index |
| other | 3 | 3 | big-endian signed 16-bit predictor, 8-bit step index |
| any | other | 0 | continue from the predictors and indices already in state |

Mode 1 reconstructs the predictor as
`(s16)((source[0] << 8) | (source[1] & 0x80))`; the index is `source[1] & 0x7F`.
This retains **nine predictor bits**, with its low seven bits zero. The previous
12-bit description was wrong.

Both header modes immediately emit the predictor(s) as the first output frame,
advance/wrap the output cursor, and decrement `samples`. The caller must therefore
supply at least one frame when mode is 1 or 3; zero underflows the original counter.
The decoder does not validate that header step indices are within 0..88.

Each following byte contains two 4-bit sign/magnitude codes:

```
bit 7     sign A
bits 6..4 magnitude A (0..7)
bit 3     sign B
bits 2..0 magnitude B (0..7)
```

In stereo, A updates the first predictor and B the second, producing one frame per
byte. The output order is `output[1] = first`, `output[0] = second`. The assembly
proves this ordering; left/right speaker labels are not established here.

In mono, A and B are consecutive frames using the same predictor and index. The
index changes between them. An odd remaining count consumes the byte but ignores
its low code. Source consumption, excluding headers, is `samples` bytes for stereo
and `(samples + 1) / 2` bytes for mono.

## State layout

The function accesses **0x24 bytes**, represented by `Hvqm4AudioState`. Some bytes
within this range are untouched. The old description of an eight-word state was
too short.

| Offset | Field | Writes |
| --- | --- | --- |
| 0x00 | `source` | end of consumed source, all non-null calls |
| 0x04 | `output` | next output frame, all non-null calls |
| 0x08 | `predictor` (`s16`) | first/mono channel predictor |
| 0x0A | reserved byte | untouched |
| 0x0B | `stepIndex` (`u8`) | first/mono channel index |
| 0x0C | reserved word | untouched |
| 0x10 | `ringBegin` | read only |
| 0x14 | `ringEnd` | read only, exclusive bound |
| 0x18 | `source2` | duplicate end source, **stereo only** |
| 0x1C | `output2` | duplicate end output, **stereo only** |
| 0x20 | `predictor2` (`s16`) | second channel, **stereo only** |
| 0x22 | reserved byte | untouched |
| 0x23 | `stepIndex2` (`u8`) | second channel, **stereo only** |

After each frame, the output pointer advances four bytes. If it is greater than or
equal to `ringEnd`, it becomes `ringBegin`. Headers use the same wrapping rule as
decoded samples. Mono leaves all bytes at 0x18..0x23 unchanged. The purpose of the
duplicate stereo cursors is unknown; the previous retry/commit explanation was
speculation.

## Decode tables and saturation

| Symbol | Address | Layout / size |
| --- | --- | --- |
| `lbl_80256EA0` | `0x80256EA0` | `s32[89][8]`, 0xB20 bytes |
| `lbl_802579C0` | `0x802579C0` | `u8[89][8]`, 0x2C8 bytes |

Both are in **`.data`**, not `.rodata` as the old notes stated. The C draft references
the original symbols; it does not emit copies of either table.

For each code, the magnitude table is indexed by the current step index and the
three magnitude bits. A positive code adds the delta and clamps only above 32767;
a negative code subtracts it and clamps only below -32768. The second table yields
the next step index. Each stereo channel has its own index; mono updates one index
after each half-byte.

## Verification

`tools/verify_hvqm4_audio.py` compiles the C with host GCC, extracts the lookup tables
from your `main.dol` into temporary files, and executes the **original function
bytes** in Unicorn's 32-bit big-endian PowerPC emulator. It compares every output
word, guard words surrounding the ring, and every state byte, including reserved
fields and cursor changes. It also checks the header's offsets and 0x24-byte size
with a 32-bit compilation. No original game bytes or tables are committed.

```sh
# Install into a local scratch directory, not the system Python environment.
python3 -m pip install --target build/wip/codec-deps unicorn
ulimit -v 3000000
PYTHONPATH=build/wip/codec-deps python3 tools/verify_hvqm4_audio.py --exhaustive

# Also compare packets read directly from your ISO, with no extraction.
PYTHONPATH=build/wip/codec-deps python3 tools/verify_hvqm4_audio.py --disc /path/to/game.iso
```

The exhaustive run passed **47,616 synthetic cases**, covering all 256 encoded byte values at
all 89 step indices in both paths, random multi-frame packets, header modes, other
mode/format values, positive/negative saturation, single-frame rings, repeated wraps,
odd mono counts, zero-count continuations, and null source. Every one of the original
function's **267 instructions** was executed. These are behavioral results; they do
not claim a ProDG byte match. With Unicorn 2.1.4, the combined disc run also passed
40 original packets (eight each from `end.h4m`, `pdemo.h4m`, `pn03.h4m`, `title.h4m`,
and `vw.h4m`), for **47,656 cases total**. Each movie contributes a header and a
continuation packet from each of its first four blocks; predictor state carries
between the two packets. `end2.h4m` has no audio.
