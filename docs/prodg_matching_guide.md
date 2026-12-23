# Matching SN Systems ProDG (GCC 2.95) on GameCube — community notes

## Confirmed example: retained exponent workspace (2026-11-26)

In the matching `_vfprintf_r` reconstruction, newlib's unused `char expstr[7]`
declared before `buf` still occupies stack space under ProDG. Omitting it shifts
the frame and live locals by eight bytes. With a scalar double, the retained
buffer, and `*(&_fpvalue) = va_arg(ap, double)`, all 1,296 instructions match.
Simplifying that explicit address expression after restoring the buffer changes
eight instructions; moving the buffer declaration after `buf` leaves ten
mismatches. This is an observed code-generation dependency, not proof of the
original source spelling. See `src/game/_vfprintf_r.c`.

Notes distilled from a real GameCube decompilation that runs game code through SN
Systems ProDG 3.8.1 (GCC 2.95.x) under wibo, with the SDK in CodeWarrior. Everything
here is compiler-level knowledge; nothing is game-specific. Treat every idiom as a
hypothesis until it holds on your own bytes: an idiom that matched one function is a
*symptom + lever + proof*, not a universal answer. (That framing is borrowed from the
PS2 BFM-decomp project's "translate through the pass, never copy the lever" rule.)

## 1. Read the allocation order before the register

When a near-miss is "the same instructions, wrong registers", the cause is usually
the allocator's *processing order*, not the source spelling. For GCC 2.95 the
relevant facts (from `gcc/config/rs6000/rs6000.h` and `gcc/local-alloc.c` in the
2.95.3 source) are:

### 1a. The handout order (REG_ALLOC_ORDER)

The allocator hands out registers in this order; a pseudo gets the first free one:

```
GPRs:  r0,  r9,  r11, r10, r8,  r7,  r6,  r5,  r4,  r3,
       r31, r30, r29, r28, r27, r26, r25, r24, r23, r22, r21, r20, r19,
       r18, r17, r16, r15, r14, r13, r12
FPRs:  f0,  f13, f12, f11, f10, f9,  f8,  f7,  f6,  f5,  f4,  f3,  f2,  f1,
       f31, f30, f29, f28, f27, f26, f25, f24, f23, f22, f21, f20, f19,
       f18, f17, f16, f15, f14
CRs:   cr7, cr6, cr1, cr0, cr4, cr3, cr2   (plus cr5 / mq near the very end)
```

Consequences that keep showing up:

- The first GPR pseudo the allocator processes lands in **r9**, the second in
  **r11**, then r10, r8, r7, r6, r5, r4, r3 — and only then the callee-saved r31
  downward. "game is in r9 in my compile but r11 in the original" means one more
  pseudo was processed first in the original, nothing deeper.
- The first FPR pseudo gets **f0**, then **f13, f12, f11, ...**. The recurring
  f12/f13 swaps are two float pseudos processed in the opposite order.
- `r0` is allocatable and comes first, but many pseudos cannot use it (r0 is not a
  valid base for addressing), so short-lived address-capable values effectively
  start at r9.

### 1b. The processing order (QTY_CMP_PRI)

Pseudos are allocated in decreasing order of

```
QTY_CMP_PRI = floor_log2(n_refs) * n_refs * size / (death - birth)
```

with ties broken by ascending pseudo number (creation order). Practical levers:

- **More references → earlier register.** Reusing one value more times pushes it
  toward r9/f0; splitting one use into a separate variable demotes it.
- **Shorter lifetime → earlier register.** Compute a value right before its use and
  it beats a long-lived rival of equal reference count.
- **Equal priority → creation order.** Two symmetric single-use values keep source
  statement order; swapping their first uses swaps their registers.

Values spanning multiple basic blocks go through global-alloc, whose allocno
ordering differs from local-alloc — use the formula as a model to test, not as
gospel, when a constant is hoisted across a branch.

## 2. The float-conversion pool-magic tell

GCC 2.95's PPC port converts integers to doubles through the constant pool
(`rs6000.md`, `floatsidf2` vs `floatunssidf2`):

| Source | Sequence | Pool magic |
|---|---|---|
| `(f64)(s32)x` | `xoris r,r,0x8000` + `0x43300000` store + `fsub` | **2^52 + 2^31** = 4503601774854144.0 |
| `(f64)(u32)x` | plain store + `fsub` | **2^52** = 4503599627370496.0 |

So you can read the original binary's `.rodata` double and recover the source
signedness: a `2^52 + 2^31` magic means the original wrote a **signed** cast (even
when the value came from a byte load with no `extsb` in sight — GCC folds the
extension into the `xoris`). Writing `(f32)(u8)b` when the original used
`(f32)(s32)(u8)b` changes the sequence *and* the required pool value, which then
fails the data placement at link time even though the instructions look fine.

## 3. Source shapes that closed real walls

Each entry: symptom, the source shape, why it works.

### 3a. A redundant `clrlwi`/`extsh` the compiler folds away

**Symptom:** original keeps a redundant zero/sign-extension before a compare
(`clrlwi r0,r10,24; cmpwi r0,0` on a value that was already `lbz`-loaded); your
compile folds it.

**Fix — obscure the value through an empty asm:**

```c
u32 raw;
__asm__("" : "=r"(raw) : "0"(state));   /* emits nothing, reuses the register */
if ((u8)raw == 0) { ... }
```

The asm output is a fresh pseudo with unknown range, so GCC re-emits the extension.
This emits no instructions of its own.

### 3b. A skipped `mr r3,r31` before a call

**Symptom:** the original sets up arg1 with `mr r3,r31` but GCC skips it because it
proves r3 still holds the value.

**Fix — clobber, then bind, then barrier:**

```c
{
    register GameEntity* arg __asm__("r3");
    __asm__ volatile("" ::: "r3");  /* destroy GCC's knowledge */
    arg = e;                        /* forced move */
    __asm__ volatile("");           /* pin it before the call */
    fn(arg, 1, 0);
}
```

### 3c. `lis/addi r4` after `mr r3` where the original has it before

**Symptom:** for `fn(e, lbl_...)` calls, the original computes the pointer argument
before the `mr r3`.

**Fix — hoist the address into a local with a pure barrier:**

```c
void* table = lbl_...;
__asm__ volatile("");
fn(e, table);
```

### 3d. A constant the original computes *after* a compare

**Symptom:** the original's `li r0,0x32F` sits after the `cmpwi`, yours sinks or
hoists it differently.

**Fix — write the if/else with direct stores in each arm, not a hoisted initializer:**

```c
if (last != KEY) {
    slot = last + 1;
} else {
    slot = 0x32F;      /* direct store, not slot = 0x32F up top */
}
```

### 3e. A store run before a call in the wrong order

**Symptom:** same instructions, wrong order among independent stores before a call.

**Fix — do not permute blindly.** Split the run into the groups the original's
scheduler interleaved, then permute *within* groups. (One real case needed
`[a, b, c, d, e]` then `[f, g, h]` where any flat permutation failed.)

### 3f. A leaf loop reloads a global's fields every iteration

**Symptom:** the original re-reads `game->field` each iteration and keeps the
pointer in a callee-saved register with a backup pair; your compile hoists the
field and the registers rotate.

**Fix — drop the pointer local entirely and write the global inline at each use:**

```c
for (i = 0; (u32)i < *(u32 *)((u8 *)GAME_GLOBAL + 0x38); i++) {
    e = *(u8 **)((u8 *)GAME_GLOBAL + 0x4) + i * STRIDE;
    ...
}
```

Removing the local changes the pseudo graph just enough that the allocator
reproduces the original's exact assignment — including a `mr r8,r11`/`mr r11,r8`
backup pair around a clobbered pointer.

### 3g. Many-argument wrapper calls

**Symptom:** a wrapper with 8+ arguments hoists an `e+offset` load into a fixed
register and the stack-argument stores come out in a different order.

**Fix — bind *two* registers:** the loaded argument and the pointer argument:

```c
register s32 j __asm__("r6") = *(s32 *)(e + 0x250);
register u8 *i __asm__("r9") = lbl_...;
fn(e, 7, 5, 4, ..., i, j, 2);
```

One binding fixed the load hoist and register; the second fixed the stack-store
order. Bindings are matching aids — they reproduce codegen, they prove nothing
about the original spelling.

## 4. Tooling notes

### 4a. Running decomp-permuter on ProDG

decomp-permuter (github.com/simonlindholm/decomp-permuter) works for ProDG with
`compiler_type = "gcc"` and a direct cc1 driver:

```sh
# compile.sh
#!/bin/sh
set -e
in="$1"; out="$3"; tmp="${out%.o}.s"
export SN_NGC_PATH=/path/to/build/compilers/ProDG/3.8.1
# timeout: wibo sporadically hangs (futex_wait, 0% CPU, forever). Without it, one
# hung compile freezes a permuter worker permanently. Normal compiles take <2s.
timeout 300 /path/to/build/tools/wibo /path/to/build/compilers/ProDG/3.8.1/cc1.exe \
  -O2 -quiet "$in" -o "$tmp"
/path/to/build/binutils/powerpc-eabi-as -mgekko "$tmp" -o "$out"
```

```toml
# settings.toml
func_name = "fn_XXXXXXXX"
compiler_type = "gcc"
```

Make `compile.sh` executable (`chmod +x`). `base.c` is your draft after `cpp -P -I include -I build/GVJE08/include`.
`target.s` is `.global FN`, `FN:`, and then the original's instruction words from the listing under `build/GVJE08/asm`, one
`.long 0x........` each; assemble it to `target.o` with `powerpc-eabi-as`. There is no script for this here. Run:

```sh
PATH=<dir with powerpc-eabi-objdump>:$PATH python permuter.py DIR -j6 --stop-on-zero
```

Judge candidates by **real instruction-match count**, not the permuter penalty
score — the two have disagreed repeatedly (a lower-penalty candidate matched fewer
instructions). A harvest script that recompiles the top-N candidates and reports
`decomp.py check`-style counts is worth having.

Start long permuter runs in the background (`nohup ... > perm-run.log 2>&1 &`) and check on them: a hung compile can stop
one for hours. Keep `timeout` in `compile.sh` as above: it makes a hung wibo fail the candidate instead of freezing the
worker.

## Companion docs

- `docs/prodg_wiki.md` — a short version of this knowledge.
- `docs/gcc295_alloc_order.md` — the allocation-order tables and worked examples
  this guide summarizes.
