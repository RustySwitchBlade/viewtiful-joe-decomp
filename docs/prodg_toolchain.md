# SN Systems ProDG toolchain notes (GCC 2.95 on GameCube)

How Viewtiful Joe (GVJE08) builds its game code with ProDG, what is reusable for
another ProDG-built GC game (VJ2, Killer7), and what is still unknown. Verified
2026-11-03 from this repo; file paths are relative to the repo root.

Viewtiful Joe is unusual: almost every other GC decomp uses CodeWarrior. Here the
**game code is SN Systems ProDG (GCC 2.95)**, while the Nintendo SDK is
CodeWarrior GC/1.2.5n, linked by `mwld` GC/1.3.2. The debugger stub, once labelled MetroTRK, is SN Systems'
own assembly (`docs/sn_debugger_stub.md`). The HVQM4 codec is CodeWarrior GC/1.3.x too, so none of this page applies
to it (`docs/hvqm4_decode.md`). Little about matching ProDG code
was public when this was written; these notes are the accumulated working knowledge.

## 1. Compiler versions and driver

- The dtk-template compiler set is downloaded to `build/compilers/`; ProDG versions
  present are `3.5`, `3.5b140`, `3.7`, `3.8.1`, `3.9.3`
  (`tools/project.py` maps `ProDG/3.5` → `prodg_35`, ..., `ProDG/3.8.1` → `prodg_381`).
- `configure.py` uses `mw_version = "ProDG/3.8.1"`.
- A version sweep (`tools/prodg_probe/`) found **3.5, 3.5b140, 3.7, 3.8.1 and 3.9.3
  produce byte-identical code** for the sampled game functions: the three in `probe.c`, and before them `fn_800E7BE8`,
  `fn_800E7ADC` and `fn_800E8398`. 3.8.1 is used because its driver runs under wibo.
  This means a remaining mismatch is a source-shape problem, not a compiler-version
  problem — but only those functions were sampled; re-run the probe before assuming
  it for a new function.
- libm is the exception: it needs `ProDG/3.8.1-libm`, which `tools/prodg_libm.py` makes from 3.8.1 (see "libm needs its
  own flags" in `TECHNIQUES.md`).
- Driver: `ngccc.exe` (not `mwcceppc.exe`). It finds `cpp`/`cc1`/`ngcas` through
  `SN_NGC_PATH`, so `tools/project.py` sets
  `SN_NGC_PATH="$PWD/build/compilers/ProDG/<version>"`. The driver names its
  dependency target `<stem>.obj`, so the build rule rewrites the first line of the
  `.d` file with `sed`. Language is chosen from the file extension; no `-lang` flag.
- Game flags (`cflags_game`): `-O2 -I include -I build/<ver>/include
  -DBUILD_VERSION=... -DVERSION_...`. No MWCC-style flags; the SDK libs use separate
  CodeWarrior flags (`cflags_dolphin`, `-fp_contract off`, `include/msl`).
- Object post-processing for ProDG is section-header-only
  (`tools/patch_object.py --prodg`); ProDG objects do not carry MWCC `.comment`
  metadata.

## 2. Linker and small-data model (the two must-keep fixes)

ProDG addresses **all** small data — `.sdata`, `.sbss` and `.sdata2` — through
**r13**. `mwld` always addresses `.sdata2` through **r2**. Two changes make mixed
linking reproduce the original:

1. `config/GVJE08/ldscript.tpl`: `_SDA2_BASE_ = _SDA_BASE_;`
2. `tools/prodg_sda_fixup.py` after linking: rewrites every D-form instruction whose
   base register is r2 to use r13.

This is safe because the original game code has no r2-based accesses at all, so every
r2 access `mwld` emits must have come from a `.sdata2` relocation. Do not remove
either piece; without them all `.sdata2` offsets differ.

The same linker script pins the stack/arena layout (`_stack_addr`, `__ArenaLo` 0x20
past the stack top rounded down 32) and lists `FORCEACTIVE` symbols.

Other linker facts:

- `mwld` strips unreferenced functions **together with their string/float data**, but
  the game's linker kept it. Per-object `keep_data=True` marks local data force-active
  (`tools/patch_object.py`; earlier work used `#pragma force_active on` and
  `tools/keep_strings.py`). This does not cover `.sbss`: wrap unused statics there in
  `#pragma force_active on`.
- Unused *static const* objects are dropped by the compiler, not the linker; make them
  global if the original kept them.
- Section starts 4 mod 8: `mwcc` aligns small-data sections to 8 and `mwld` pads to
  that. Some original SDK objects started 4 mod 8; `section_align={".sbss": 4}` fixes
  it (patched by `tools/patch_object.py`). ProDG game objects use the same option for
  `.rodata` alignment (see below).

## 3. COMMON symbols

ProDG emits uninitialized globals as **COMMON**, which `mwld` rejects next to the
original definitions. Keep game variables `extern` (see `src/game/task.c`) until a
file's data is placed. Do not define an uninitialized global in a unit that must link
beside the original data.

## 4. Constant pools and `.rodata` (the biggest time sink)

- **GCC pools string literals per file but float constants per function.** Shared
  strings prove two functions share a source file; shared float values prove nothing.
- Pool order follows **first use during expansion**. To move a float earlier, load it
  into a local first; a dead initializer at the top (`f32 dead = 0.0f;`) can pin the
  first slot.
- A pool that holds a double makes the unit's `.rodata` 8-aligned, with its end padded
  to 8 bytes; without a double it is 4-aligned and not padded. A unit with a double whose
  own constants start or end at 4 mod 8 needs its neighbour in the same file, or the
  neighbour's constant defined in it by name. An extra unused constant
  in the original pool is defined by name too. Back-to-back pools with no padding mark
  one source file. Cut units where a pool ends at 0 mod 8.
- A unit's `.rodata` can start 8-aligned; if constants link 4 bytes early and the
  original has a padding word in front, the previous file ended with padding. Use
  `section_align={".rodata": 8}`.
- An unreferenced float at the end of a pool (dtk merges it into the previous symbol,
  size 8) is most likely the pool of a function the original linker stripped.
- `promote_unit.py` pads `.rodata` ends to 8 bytes, which can swallow the next unit's
  constant. When it disagrees, place the range by hand: start = first referenced
  constant, end = start + compiled `.rodata` size.

## 5. Matching idioms (aids, not original source spelling)

These reproduce ProDG's output; none of them proves what the original source looked
like. They are cheap to try, in roughly this order:

- Write natural C from the assembly; do not repair m2c output. Copy the shape of an
  already-matched neighbour when one exists.
- **Statement/store order**: independent stores often come out reversed; swap them.
  A `__asm__ volatile("" ::: "memory");` between store groups fixes group reversals;
  a preceding local zero can also pin the order.
- **Register bindings**: `register T* p __asm__("r9") = ...;` when the original keeps
  a value in a specific register (e.g. a comparison hoisted into CR4). Remove each
  experimentally; keep only those that are needed.
- **Pointer temp to defeat copy propagation**: `new_var = &current;
  h->currentFrame = (*new_var) + 1;` (found by the permuter).
- **Ternary vs if**: `frame = cond ? x : last;` vs `frame = last; if (cond) frame = x;`
  changes instruction order.
- **Bitfields**: a run of single-bit `rlwinm`/`oris` on one word is bitfield stores;
  GCC will not fold the equivalent mask algebra. Write through a bitfield view.
- **`rlwinm` masks count from the most significant bit**: this is the PowerPC convention,
  not a compiler quirk. PowerPC bit `n` is C bit `31 - n`, so `rlwinm r0,r0,0,24,20` keeps
  bits 24..31 and 0..20 and comes from `x &= ~0x700`.
- **Switch/range shape**: `subi; clrlwi; cmplwi 4; bgt` came from a `switch` with
  cases 1/2 and `if ((u32)(state - 3) <= 4)` in `default:`, not from `case 3 ... 7`.
  Get the tree shape right before chasing register allocation.
- **Prototype parameter order matters** even when registers do not change: argument
  setup follows declared order, and int/float registers are independent. Try floats
  interleaved among the ints.
- **Unused return values**: if the original sets `r3` after a call's constant
  arguments, the callee likely returns a value the caller ignores — declare it `int`,
  not `void`.
- **Multi-width constant stores**: `li r0,0` followed by `stb/sth/stb` wants
  `register int zero asm("r0"); zero = 0;` and stores of `zero`.
- **ABS as two calls**: `x < 0 ? -x : x` with `x` a call evaluates the call twice.
- **`memset` builtin convention**: call through a GCC asm symbol alias when ProDG's
  builtin calling convention is not what the original used.
- **`bl __main`** at the top of `main` is inserted by GCC; do not write it in C.

## 6. Verification workflow

- `tools/decomp.py draft FN` → m2c draft with headers; `check FN FILE.c` → ProDG
  compile + instruction diff + `tools/strict_check.py`; `add FN FILE.c` → own unit,
  link, keep only if the DOL matches.
- `strict_check.py` covers constants, call targets and branch destinations since
  2026-11-03. `hand_check.py` prints `MATCH` or a score and each diff as
  `want -> got` (want first — easy to read backwards).
- **The only proof is a full `ninja` that exits 0 and prints `build/GVJE08/main.dol: OK`**,
  plus `dtk shasum -c`. A configure error can leave a stale `main.dol` whose hash still
  looks right; check ninja's exit and output, not just the hash.
- `python3 tools/checkpoint.py` runs every check and regenerates progress tables.
- Broad search: `tools/match_search.py` (permuter-based) is the finisher for near
  misses; a `decomp-permuter` copy that you put in `build/tools/` (gitignored) drives
  `cpp → cc1 → as` directly, assembles `target.o` from the original instruction words,
  and uses `compiler_type = "gcc"`.
- Behavioral verification (`tools/verify_hvqm4_audio.py`, `tools/ppc_emulation.py`) runs
  candidate and original as 32-bit big-endian PPC (Unicorn or native gcc-12). It
  proves behavior, **not** byte matching.
- decomp.me has no ProDG 2.95 compiler for `gc_wii`; scratches cannot reproduce this
  codegen. Don't spend time there.

## 7. Environment pitfalls

- `wibo` can die with SIGSYS in restricted sandboxes (empty output, no object).
  Both compilers run through it, so ProDG and CodeWarrior are affected alike. Run compilation outside that sandbox.
- Run dtk and full builds under a memory cap: `ulimit -v 6000000`. A bad config has
  made dtk try to allocate 96 GiB and can take the desktop down.

## 8. Reusing this on another ProDG GC game

1. Confirm the game is ProDG: sweep compiler versions on a few known functions
   (`tools/prodg_probe/` is self-contained). Start with 3.8.1 + `-O2`.
2. Grep the DOL for `<< Dolphin SDK - <lib>` build stamps and map each lib to an
   exact public source before adapting anything (method in `docs/sdk_stamp_index.md`).
3. Copy from this repo: the `ProDG/*` entries and `cflags_game` in `configure.py`,
   the ngccc rule and `prodg_sda_fixup.py` hook in `tools/project.py`,
   `tools/prodg_sda_fixup.py`, `tools/patch_object.py`, `tools/keep_strings.py`, and
   the `_SDA2_BASE_`/stack/`FORCEACTIVE` pattern in `config/GVJE08/ldscript.tpl`.
4. Expect the same three walls: r13 small data, COMMON symbols, per-function float
   pools with 8-byte padding.
5. Keep `keep_data`/`force_active` for stripped data, `section_align` for 4-mod-8
   sections and 8-aligned `.rodata` starts.
6. Verify with a full link; nothing else counts.

What does **not** transfer: engine structs, splits, symbols, and every function body.
Those are per game.

## 9. Open questions

- The original source spelling is unknowable from the binary; all idioms above are
  matching aids.
- Version equivalence was sampled, not proven for every function.
- It is not verified that VJ2/Killer7 use this same driver/flags — the shared engine
  and era make it likely, but confirm with a probe first.
