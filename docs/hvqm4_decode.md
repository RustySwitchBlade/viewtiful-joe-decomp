# HVQM4 video entry points and block-code expansion

> **Status:** all 37 codec functions (23,532 B) are linked, in `src/hvqm4/`. This code is CodeWarrior, not ProDG;
> see "Matching the codec" below. Dated sections, near-miss scores and "stuck" notes describe the state of their day.

Behavior-verified reconstructions, 2026-11-03:

| Function | Original bytes | Role |
| --- | --- | --- |
| `fn_801F4828` | 0x454 | intra-frame entry: streams, decode passes, three output planes |
| `fn_801F4C7C` | 0x24 | one-reference wrapper, passing output as the other reference |
| `fn_801F4CA0` | 0x488 | inter-frame entry: streams, parameters, reconstruction call |
| `fn_801F008C` | 0x2BC | Huffman/run-length expansion into block-code bytes |

The four drafts total **3,004 original code bytes**. The shared packet/stream types are in
`include/hvqm4_video.h`; the linked sources are in `src/hvqm4/`. The comparisons below
compiled the drafts, and the other entropy and pixel helpers execute
from the original binary during real-frame comparisons.

Subsequent work also reconstructed the recursive Huffman table builder, both
primitive bit readers, the stream initializer and global lookup initialization.
The candidate then built its own Huffman tables for real frames.

## Codec region correction

The earlier map identified only `0x801F40D8..0x801F6208` as codec code. Actual video
calls reach helpers starting at **0x801EF968**. The contiguous codec region ends
at **0x801F5554**, immediately after the audio decoder: **0x5BEC bytes, 37 functions**.

Evidence for the boundaries includes the linked CodeWarrior debugger driver ending
at 0x801EF968, the frame call chain through `fn_801F001C` to `fn_801EF968`, and the
runtime wrappers and floating-point arithmetic after 0x801F5554. The audio tables
also end at 0x80257C88, the data symbol used by the following runtime wrapper.
`fn_801F5600`, previously described as a linked codec helper, is outside this region.
This is a library-region map, not a claim that all 37 functions were one source file.

## Packet and stream layouts

The intra packet header is 0x48 bytes: two parameter bytes, a reserved halfword,
two `u16` window coordinates and sixteen `u32` offsets. The inter header is 0x4C:
six parameter bytes, a reserved halfword and seventeen offsets. Each offset is
relative to the end of its respective header, not the start of the packet.

At each referenced chunk, the first `u32` is copied to the stream length. Zero
length sets the stream pointer to null; otherwise the pointer skips that word.
The entry resets the bit index to -1. It preserves the cached word and the table
pointer, which the verified setup function had installed earlier.

| Stream offset | Field |
| --- | --- |
| 0x00 | next encoded word pointer |
| 0x04 | length copied from chunk |
| 0x08 | cached encoded word |
| 0x0C | signed bit index, reset to -1 |
| 0x10 | Huffman table pointer |

The first thirteen offset-to-state bindings are common to both entries:

```
packet index:  0     1     2     3     4     5     6     7     8     9    10    11    12
work offset: 618C  61B4  61A0  61C8  60D8  6150  61DC  60EC  6164  61EC  6100  6178  61FC
```

Intra indices 13..15 bind 0x6114/0x6128/0x613C. Inter indices 13..16 bind
0x620C/0x6220/0x6248/0x6234. Both entries copy the packet flags to work+0x8198.
Inter also copies scale and motion-parameter bytes into 0x8199..0x819D; their
horizontal/vertical pairs are interleaved there, unlike the packet ordering.

Both entries initialize four Huffman tables through `fn_801F001C`. Inter initializes
two additional tables. Both store the limits `127 << scale` and `-128 << scale` at
0x8190/0x8194. The C uses unsigned shifts for the negative bit pattern.

The intra path calls block-code expansion, the predictor/delta pass, window setup,
a window-bounds pass, then reconstructs each plane through `fn_801F17F0`. Output
advances by each plane's pixel count. The inter path calls `fn_801F38C0` with the
context, output and two reference pointers. The mode-0x20 wrapper supplies output
again as the second reference.

## Huffman/run-length expansion

`fn_801F008C` fills only the low bytes of the three padded block tables. The high
bytes and borders remain untouched. Zero-run counters persist across row boundaries.

A Huffman table stores its root at word 1 and leaf values starting at word 2.
Nodes numbered 256 or greater use child slots `node + 2 + bit * 512`. Bits are read
most significant first. A negative bit index reloads the next encoded word and
resets the index to 31. Decoding ends at a leaf below 256.

Luma codes come from stream 0x618C. A decoded zero reads a count from 0x61B4;
that many **additional** zero entries follow the current entry. Values are narrowed
to signed 16 bits before the zero test, then stored as bytes.

Chroma uses streams 0x61A0/0x61C8. One decoded symbol splits into two codes: its low
nibble goes into plane 1 and the next nibble into plane 2. A zero symbol starts a
shared zero run for both planes. Both loops advance two bytes per entry and skip
four bytes after each row, preserving the two padded border entries.

## Verification and limits

> The comparison scripts compiled drafts that no longer exist, and are not in this repository. The results below are
> from 2026-11-03.

The final combined run passed:

- **906 synthetic entry cases**, including empty/nonempty streams, shuffled offsets,
  preserved cache/table fields, parameter copying, output stepping and exact helper
  call order/arguments. Lower-level calls are stubbed only for these cases.
- **1,000 direct block-code expansion cases**, executing the reconstructed routine
  without stubs. Cases cover leaf roots, multi-level trees, signed leaf narrowing,
  bit-cache reloads, runs across rows, zero-sized grids and shared chroma runs.
- **96 real decoded frames**, eight frames from each of the first two blocks of all
  six movies. The candidate uses the reconstructed entries, block-code routine and
  setup; remaining codec helpers execute unchanged from the original DOL.

For real frames, all YUV bytes, all three output/reference buffers and their guards,
complete work areas, contexts, packet bytes and codec globals agree with original
execution. All **751 original instructions** across the four reconstructed functions
were executed. The emulator now maps original BSS and sets the small-data registers
from `__start`, required by the entropy helpers.

A complete metadata scan found 21,163 video chunks: 718 mode-0x10 and 20,445
mode-0x20, with no mode-0x30 chunks. The direct two-distinct-reference entry therefore
has synthetic setup/call coverage; real packets exercise the same entry through
the mode-0x20 wrapper. These results do not establish unused motion paths or a full
independent codec implementation.

### Correction to earlier real-frame evidence

The first corpus run above omitted global clamp/reciprocal initialization, leaving
those BSS tables zero. That made its frame agreement weaker than representative
movie decoding. The harness now executes original and reconstructed `fn_801F3EB4`
and checks every lookup entry against the expected formulas before frame tests.
The corrected full run passed all 96 frames, with 76 nonuniform luma planes, using
the reconstructed recursive builder as well as block-code expansion.

A second script added 4,488 direct bit/byte reads, 3,800 tree builds and 36 empty-stream checks.
All 594 original instructions in the five new functions were covered. The predictor/delta
and pixel routines were still the original's in these runs. Scalar stack-argument delivery
is verified by `tools/verify_ppc_arguments.py`. No original game bytes or tables are
committed by the comparison tools.

## Matching the codec

The whole region is Hudson's prebuilt library, so it isn't built like the game around it. Evidence: the first
natural-C drafts matched byte for byte under CodeWarrior after scoring near zero under ProDG, and `_savegpr_NN` calls,
`cmpwi r8,7; blt` and low-register allocation are CodeWarrior habits.

- **Compiler:** GC/1.3, 1.3.2 and 1.3.2r give identical code. GC/1.2.5n and 2.0 don't match.
- **Flags:** the SDK's `-O4,p -inline auto` set, plus `-sdata 0 -sdata2 0`, because its globals use `lis`/`@l`, not r13.
- **Tools:** all run through `wibo`, so they need an environment that allows it. Don't use `hand_check.py`, `match_search.py`
  or `decomp.py` here: they compile with ProDG.

  | Tool | Use |
  | --- | --- |
  | `tools/show_asm.py FN` | read the original assembly |
  | `tools/cw_check.py --diff FILE.c` | compare a draft, as `want -> got` |
  | `tools/cw_check.py --shape FILE.c` | the same, ignoring register numbers: shows whether the structure is right |
  | `tools/cw_variants.py FN TEMPLATE.c` | try every combination of `@name[a\|b]@` choices; the fastest way to settle types and order |
  | `tools/cw_search.py FILE.c` | best-first search over source edits. Its edits don't preserve meaning, so read what it produces. `--declarations` only reorders declarations, and `--safe` also swaps statements |
  | `tools/cw_asm.py FN OUT.c` | generate an `asm` function, only for code that really looks hand-written |
  | `tools/land_codec.py FILE.c` | link a match into `src/hvqm4/`; undone if `main.dol` doesn't match any more |
  | `tools/rank_unmatched.py --codec` | list what's left, roughly hardest first |
  | `tools/verify_hvqm4_audio.py` | compare the audio decoder's behaviour with the original in an emulator |
- **Headers:** `include/hvqm4_codec.h` has the state, block and motion-compensation types. `include/hvqm4_helpers.h` has inline
  helpers in forms that have matched. `Hvqm4State` is typed for reading and setting up; some landed units declare their own small
  structs, which were written first.
- **Proof:** `strict_check.py --linked` only covers `game/` units, so for codec units the `main.dol` hash is the proof.
- **Units:** each function has its own file, except that `fn_801EF968.c` also holds `fn_801EFF7C` and `fn_801EFFDC`.
  The original was probably fewer files.
- **Hand-written code:** `fn_801F18E4`, `fn_801F1908`, `fn_801F1A2C` and `fn_801F1B40` (the motion copy routines, with
  `lwzux` and `rlwimi`) look like assembly, so they are `asm` functions. That's an inference from the code's style.
- **Reference:** github.com/Tilka/hvqm4 (`h4m_audio_decode.c`, `symbols.inc`) is a reverse-engineered decoder that
  gives original-looking names and structs. This build's state is larger (0x81A0 against 0x6CD8), with two extra
  0xA64-byte nest tables at 0x6CC5 and 0x7729.

### Function names (inferred by matching behaviour to Tilka's decoder)

| Address | Name | Address | Name |
| --- | --- | --- | --- |
| `fn_801EF968` | `_readTree` | `fn_801F15D0` | `IpicBlockDec` |
| `fn_801EFF7C` | `getByte` | `fn_801F1714` | `IpicLineDec` |
| `fn_801EFFDC` | `getBit` | `fn_801F17F0` | `IpicPlaneDec` |
| `fn_801F001C` | `readTree` | `fn_801F18E4` | `_MotionComp_00` |
| `fn_801F008C` | `Ipic_BasisNumDec` | `fn_801F3EB4` | `HVQM4InitDecoder` |
| `fn_801F0348` | `IpicDcvDec` | `fn_801F40D8` | `HVQM4InitSeqObj` |
| `fn_801F09D8` | `WeightImBlock` | `fn_801F40FC` | `HVQM4BuffSize` |
| `fn_801F0B88` | `IntraAotBlock` | `fn_801F4164` | `HVQM4SetBuffer` |
| `fn_801F0DB0` | `GetAotSum` | `fn_801F4828` | `HVQM4DecodeIpic` |
| `fn_801F1028` | `GetAotBasis` | `fn_801F4C7C` | `HVQM4DecodePpic` |
| `fn_801F12C8` | `GetAot1` | `fn_801F4CA0` | `HVQM4DecodeBpic` |
| `fn_801F0520` | `MakeNest` | `fn_801F2750` | `GetMCAotSum` |
| `fn_801F2DB4` | `GetMCAot1` | `fn_801F29C8` | `GetMCAotBasis` |
| `fn_801F20A8` | `PrediAotBlock` | `fn_801F2F40` | `MCBlockDecMCNest` |
| `fn_801F3148` | `MCBlockDecDCNest` | `fn_801F38C0` | `BpicPlaneDec` (from its caller) |
| `fn_801F1CB4` | `decode_PB_cc` | `fn_801F32F8` | `spread_PB_descMap` |

`fn_801F08C0` has no counterpart in Tilka's decoder: it builds this build's extra nest tables. `fn_801F1908`, `fn_801F1A2C` and `fn_801F1B40` are the other
`_MotionComp` variants.

Many of Tilka's smaller functions are inlined here rather than separate: `getDeltaDC`, `decodeSOvfSym`, `decodeUOvfSym`, `initMCHandler`, `resetMCHandler`,
`setMCTop`, `setMCTarget`, `setMCNextBlk`, `setMCDownBlk`, `getMVector`, `MotionComp`, `_MotionComp`, `OrgBlock`, `dcBlock`, `setCode`, `setHVQPlaneDesc`.

### A working order

1. Write the function with Tilka's helpers as `static inline` functions, and get `cw_check.py --shape` close to clean. Instruction
   count is the first thing to fix, because it usually means a helper or a temporary is missing.
2. Once the shape is clean, only register numbers are left. **Read them off the original.** Label each register with the variable it
   holds, then declare the variables in that order: volatile registers ascending (r4, r5 ... r12), then non-volatile descending (r31, r30 ...).
   Give a named local to anything that has its own register, even values you'd assumed were temporaries. Assign in separate statements. This
   closed `fn_801F0520` (232 instructions) after a blind search stalled at 0.887.
3. Then try `cw_variants.py` or `cw_search.py --declarations` on what's left. If declaration order has no effect at all, the variable
   probably isn't a local in the original: see the patterns below.
4. Land with `land_codec.py`, then run `tools/checkpoint.py`.

### Matching notes

- **Statics share a base.** `fn_801F3EB4` reaches all three tables from one `lis`/`addi` (`stw r4,0x200(r3)`), which only
  arrays defined in the same file produce. `src/hvqm4/fn_801F3EB4.c` defines them as globals, and the other files read
  them as `extern`.
- **`u16` locals get copied out of loops.** Passing a `u16` local to an `int` parameter inside a loop makes the compiler
  hoist a `mr` above the loop, which explains otherwise odd copies (`fn_801F17F0`).
- **`x++` in an expression avoids a reload:** `st->next = *++st->lineCurr;` (`fn_801F1714`).
- **Neighbour values passed as `int` locals** give the late `clrlwi r6,r6,24` before a call taking `u8` (`fn_801F15D0`).
- **Assignment chains reverse:** `a[0] = a[1] = a[2] = a[3] = v` stores from `a[3]` down (`fn_801F15D0`, `fn_801F0DB0`).
- **Hudson wrote small inline helpers, and they shape the code.** Register numbering only comes out right when the same
  helpers exist: `OrgBlock` (`fn_801F0B88`), `setCode` (`fn_801F4828`, `fn_801F4CA0`), `dcBlock`, `getBit`, `decodeHuff`.
- **The Huffman tree has a real 2D array,** `s32 array[2][0x200]` at offset 8. Writing `array[getBit(s)][pos]` took
  `fn_801F008C` from 0.58 to 0.95; flat `nodes[bit * 0x200 + pos]` can't produce the same code.
- **Declaration order decides register numbers.** Declare without initializers, assign later as statements, and permute
  each separately (`fn_801F008C`). `tools/cw_search.py` now tries this itself.
- **Non-`const` tables keep loads in order.** A `const` table lets the scheduler move its load past a store, which the original
  doesn't do (`fn_801F5128`).
- **A byte variable can pick the right register.** `u8` for the packed byte in `fn_801F5128`'s mono loop, inside its own
  block, gave the numbering the original has.
- **`x = (u8)x;` on a `u8` parameter** gives the original's `clrlwi r7,r7,24` (`fn_801F0B88`). This is a matching aid.
- **A byte store of a comparison narrows the idiom; an `s8` lvalue doesn't.** `cntlzw(2-x) >> 5` (the `x == 2` idiom) becomes
  `rlwinm rX,rX,27,24,31` when stored to a `u8` field but stays `srwi rX,rX,5` when the lvalue is `s8`-typed: write
  `*(s8*)&field = (u32)x == 2;` — keeping the comparison unsigned — or CW re-numbers the surrounding registers and drops
  hoists (`fn_801F4164`, landed).
- **Reuse a variable to pin an expression.** CodeWarrior forward-substitutes a single-use local into its use, which reorders the code and changes which
  value is numbered first. Redefining a variable the expression reads stops that, because the value can no longer move past the redefinition. `getBit` needs
  `value = (word >> bit) & 1; word = bit - 1; s->bitIndex = word;` and `fn_801F2F40` needs `px = (s32)mc->target; py = (x >> 1) + px; px = ...; nest = (u8*)(py + px);`.
  Odd-looking reuse of a local is often the real shape, so try this whenever the instructions are right but a pair of registers is swapped.
- **Tree and bit fields are reached separately.** Declare streams as `BitBufferWithTree` in a local `State` struct, with no cast, and give `decodeHuff` a local
  `BitBuffer* b = &s->buf;`. The tree read then folds to `lwz rX,24928(rY)` while the bit fields go through a pointer, as the original does (`fn_801F1028`).
- **Out-of-line copies of inline helpers.** Past the inline depth, `static inline` helpers are emitted after their caller, in order. `fn_801EFF7C` and `fn_801EFFDC`
  are those copies of `getByte` and `getBit`, so they share `src/hvqm4/fn_801EF968.c` with the recursive `_readTree`, and CodeWarrior expands the recursion on its own.
- **Pointers the optimizer made.** Write `hi[skip]`, not `hi2 = hi + skip`, and the loop's strength reduction creates the pointer itself.
  The clues are `add rD,skip,hi` with the offset first, and a pointer that takes the lowest registers (`fn_801F08C0`).
- **A narrow local changes its register.** `u8 n` took r5 whatever the declaration order, and `s32 n` fixed it (`fn_801F1CB4`). Try `s32` first
  for counts and values, even when the field is a byte.
- **Function level or block level matters.** Moving all of `fn_801F2F40`'s locals to function level, with `i` first, put them in the right order.
  In `fn_801F1CB4` the opposite was needed: `n` is declared inside the loop.
- **Index-derived pointers follow statement order.** With `m = &mc[i]; plane = &state->planes[i];` in the loop, the order of those two
  statements decides which induction pointer comes first (`fn_801F2F40`).
- **Pointer plus a sum.** `p + (a + b)` is emitted as `t = a + p; result = b + t`, which isn't the order written. For `add r27,r0,r5; add r27,r4,r27`
  with r5 the target, the form is `target + (mul + (px >> 1))` (`fn_801F2F40`).
- **`rlwimi` in place.** `bits = ((hi << 8) & 0xFF00) | lo` emits `mr bits,lo; rlwimi bits,hi,8,16,23`. The `mr` disappears when both get the same register, so
  `fn_801F1028`'s in-place form only needed `bits` declared after the variables that must take r7. `fn_801F29C8` keeps the `mr`. A `u16` result also gives `rlwimi`,
  but adds a `clrlwi`.
- **r0 can't hold a base.** A value used as `rA` of an `addi` or a load is barred from r0. That's why a value can sit in r3 while r0 looks free.
- **Often there's no local pointer.** `fn_801F17F0` matched only with `state->planes[planeIdx].width` written out each time: the compiler's
  shared temporary gets different register numbers from a declared `plane`. Try this whenever a pointer has the wrong register. It also fixed `fn_801F3148` (`blocks[off - safe].type` then `.value`, sharing an address) and
  `fn_801F09D8` (`(lbl_80336928 + 128)[...]`, not a `clip` local).
- **Loop pointers advance in reverse.** Source `m++; plane++;` emits the plane's `addi` first (`fn_801F1CB4`).
- **Compute shared arguments once.** A dispatcher's arguments set up before its branches mean an inline helper took them as
  parameters (`_MotionComp`, `from` in `fn_801F2F40`).
- **Separate statements can differ from one expression:** `nest = a + b; nest += c; nest -= 32;` beat every single-expression form in
  `fn_801F2F40`.
- **Local variables can sit on the stack.** When all 18 non-volatile registers are in use, the allocator spills the least-used variables,
  so a stack slot in the original can just mean you're one variable short (`count` in `MotionComp`, `fn_801F38C0`).
- **A draft that scores low may still be close.** `cw_check.py` scores fall quickly when registers are renumbered. Compare
  instruction counts first: when they match, you're probably down to types and declaration order.
- **When a search stalls,** the cause has usually been a missing helper or a wrong type, not an unlucky search. Read the
  assembly for what repeats, and name that repetition as a helper.
- **Solved:** `fn_801F4164` differed only in `srwi` against `rlwinm` on four `x == 2` flags. Tried: `?:`, casts, int locals, signed
  fields, C++ mode, `__cntlzw`, inline helpers and comma expressions. Only `volatile` or inline `asm` gives `srwi` in a small test,
  and in the real function `volatile` adds stack traffic and `asm` disturbs other registers (0.958).
  **Solved 2026-11-05:** the lvalue's signedness, not the comparison's spelling. `*(s8*)&plane->shiftX = (u32)hSamp == 2;`
  gives `srwi`+`stb`; a `u8` lvalue narrows to `rlwinm 27,24,31`, an `s32` lvalue stores `stw`. Only the s8-pointer form
  with the *unsigned* comparison keeps the original register allocation and the early `hSamp*4` hoist. Landed 433/433.
- **Then stuck, linked since:** `fn_801F38C0`'s `bits` landed in r0 rather than r4, and `ref` in r3 rather than r0. Tried: types, function-scope declarations and
  no `ref` local. `getMVector` was written as a macro in that draft because an inline function adds copies.
- **Solved 2026-11-08:** `fn_801F0348`. CodeWarrior keeps `&s->buf` in a register only when the decode sits in an
  extra loop level, which is why `dcValues` (inside `decodeSOvfSym`'s `do`/`while`) was hoisted and `dcRle` was not. A one-trip
  `for (n = 0; n < 1; n++)` around the `dcRle` decode was the matching aid (replaced since). Then: plane-level declarations
  in register order (curr, prev, rle, value, hBlocks, x, y, safe), loads ordered safe/hBlocks/curr/y, and the update written as
  `t = value + delta; top = (++prev)->value; (curr++)->value = t; value = (top + (u8)t + 1) >> 1;` with `t` declared before `top`.
