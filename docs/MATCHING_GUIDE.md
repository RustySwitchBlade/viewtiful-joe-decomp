# Matching guide: ProDG (GCC 2.95) and CodeWarrior on the GameCube

A reference to look things up in while you match. For how the work was organised, read [METHODOLOGY.md](METHODOLOGY.md).

It covers the two compilers found in *Viewtiful Joe* (GVJE08):

- **ProDG 3.8.1** by SN Systems, based on GCC 2.95: the game and its C library;
- **CodeWarrior**: Nintendo's SDK (GC/1.2.5n) and a movie codec (GC/1.3.x).

### How far to trust it

- Each entry gives a **symptom** in the original's instructions, a **cause**, a **fix** and an example file. The example matches
  and is spelled that way.
- The causes are less certain. Some were read in the compiler's own output, and the text says so. Most are inferred
  from what worked.
- Most entries rest on one or two functions. Try them on your own bytes.
- A match never proves the original spelling.

File names without a folder are in `src/game/`. "`fn_A` in `fn_B.c`" means the function is in a file named after its first
function. "Draft" is your version.

Some terms: the *pool* is the block of constants that belongs to a function or file. *Small data* are objects that the code
reaches with one instruction, as an offset from r13 (or r2); `sym@sda21` in a listing means that. The *graphics FIFO* is the
hardware address that graphics commands are written to. *COMMON* is where a compiler puts uninitialised globals for the linker
to place.

## 1. Check these first

Many functions that looked impossible came down to one of these:

1. **Wrong compiler or flag** (section 2). Many tiny functions in one region score near zero.
2. **Wrong prototype of a called function** (3.1). Arguments are set up in the wrong order.
3. **A cast pointer where a struct field belongs** (3.3). One load comes a little too late.
4. **Code that was written twice** (3.2). The compiler joined it; the original shows it once.
5. **Two functions from one source file** (section 4). The constants don't fit where they must go.
6. **Signed against unsigned** (3.5, 3.8).

Get the number of instructions right before you look at order, and the order right before you look at registers.

## 2. Which compiler, which flags

### Fingerprints

Counted in the original code of this game:

| | Functions | Begin with `stwu r1` | Begin with `mflr r0` | Copy with `addi rA,rB,0` | Copy with `mr` |
| --- | --- | --- | --- | --- | --- |
| Game, ProDG 3.8.1 | 4,552 | 3,545 | 0 | 0 | 20,308 |
| SDK, CodeWarrior GC/1.2.5n | 856 | 26 | 478 | 1,260 | 986 |
| Codec, CodeWarrior GC/1.3.x | 37 | 29 | 0 | 1 | 301 |

- **ProDG:** `stwu r1,-N(r1); mflr r0`, saves several registers with `stmw`, return address at `N+4(r1)`.
- **CodeWarrior 1.2.5n:** `mflr r0; stw r0,4(r1); stwu r1,-N(r1)`.
- **CodeWarrior 1.3.x also begins with `stwu`.** Look for `_savegpr_NN` calls or separate `stw r31`, `stw r30` instead of
  `stmw`, and for `cmpwi r8,7; blt` where GCC writes `cmpwi r8,6; ble`.
- **First registers used:** ProDG hands out r9, r11, r10, r8, r7 ... and f0, f13, f12 .... CodeWarrior takes the lowest free
  one.

### Flags

| Symptom | Flag | Example |
| --- | --- | --- |
| ProDG code reaches every global with `lis`/`@ha`, never through r13 | `-G0` | `fn_801B3840.c` |
| The same in CodeWarrior code | `-sdata 0 -sdata2 0` | the codec, `src/hvqm4/` |
| A 256-byte table reached as small data | `-G256`, and give the array its size: `[256]`, not `[]` | `include/libgcc2_di.h` |
| CodeWarrior: only the instruction order differs, in every function | `#pragma scheduling off` | `src/dolphin/exi/EXIBios.c` |

For the game itself, `-O2` was the only optimisation setting needed. ProDG 3.5, 3.5b140, 3.7, 3.8.1 and 3.9.3 gave the same code for
the three functions tested. That is a sample, not a proof.

## 3. ProDG / GCC 2.95

### 3.1 Prototypes

A wrong prototype looks like a scheduling problem. In the 10,776-byte `fn_8016C734` (`fn_8016C688.c`), 720 orders of stores
failed on the last 19 words. Four corrected return types fixed them.

| Symptom | Cause | Fix | Example |
| --- | --- | --- | --- |
| Two argument moves swapped before a call | The callee returns a value that nobody uses | Declare its real return type, not `void` | `fn_80039A30` in `fn_8003984C.c` |
| Float and integer arguments loaded in the wrong order | Arguments are prepared in the prototype's order. Floats and integers use separate registers, so the call looks the same | Move the float parameters among the integers | `fn_8006D00C` in `fn_8006CDBC.c` |
| `crclr cr1eq` before a call | The callee has no prototype, or a variadic one | Declare it that way | `qsort.c`, `fn_80119B94.c` |
| The same before a `memset` you can't explain | The compiler's own way to clear a local struct | `T v = {0.0f, 0.0f, 0.0f};` | `fn_80158554.c` |
| A pointer is put in r4 before an indirect call that seems to take one argument | It is the handler's second argument | `table[state](e, p)` | `fn_80065124` in `fn_80064F54.c` |
| `lbz r4; clrlwi r0,r4,24; cmpwi r0,255`, then a call with r4 | The callee's parameter is 16 bits wide in this file | Declare it `u16` | `fn_800FE664.c` |
| Your draft has an extra `clrlwi` on a call's result | The callee returns a byte | Declare it `u8` | `fn_800F947C.c` |
| `lbz r9; addi r9,r9,1; clrlwi r5,r9,24; stb r9` before a call | The increment was inside the argument | `f(e, e->a, ++e->b)` | `fn_80159A3C.c` |

### 3.2 Code that was written more than once

GCC joins identical ends of branches very late, after it has ordered the instructions. Code you see once may have been
written several times. Roughly a quarter of the findings from the last run concern this.

| Symptom | Fix | Example |
| --- | --- | --- |
| A constant chosen by a condition is stored to a field and read straight back | `if (c) e->f = 1; else e->f = 2;`, not `e->f = c ? 1 : 2;` | `fn_8005C608.c` |
| The statement after such a store loads its fields too late | The same: with two stores, the loads don't wait | `fn_80054530.c` |
| A clamp after an `if`/`else` uses a constant that was loaded before the branch | Write the clamp in both arms | `fn_800AC8B8` in `fn_800AC870.c` |
| A compare whose result nothing uses, before a store | An `if`/`else` whose arms compile to the same store | `fn_800D5FC4.c` |
| Two neighbouring case values are tested separately and go to the same block | Give each case its own copy of the body | `fn_800AB2D0.c` |
| One `bl` serves two arms with different arguments; the draft has two | Repeat the statement after the call in each arm, or end the arm with its own `return` | `fn_80108AD4.c`, `fn_80124870.c` |
| The reverse: the original keeps equal calls apart, the draft joins them | Write the statement after them once, behind the `if`/`else` | `fn_80028AD4.c` |
| The draft leaves out `mr r3,r31` before the first call, because r3 still holds the parameter | Write the early exit as its own `if (p == NULL) { ...; return; }`, with a copy of the shared end | `fn_800C9CAC.c` |
| Joining leaves a few instructions duplicated | Write the shared block once and `goto` it | `fn_8001B1B4` in `fn_8001AADC.c` |

### 3.3 Loads: repeated, or late

**Use real struct fields.** With `*(f32 *)((u8 *)p + N) = v` the compiler has to assume that the store may change a global, so
the next load of a global waits. With `p->field = v` it doesn't. The scheduler's trace shows this directly. `fn_80152220.c`
matched after this one change; 8,000 automatic variations had not found it.

| Symptom | Cause | Fix | Example |
| --- | --- | --- | --- |
| A global pointer is read again after a byte store | A `char` store may overlap anything | `*p = x; p++;` instead of `*p++ = x` | `fn_801B9294.c` |
| `lis; addi; lwz off(r)`, and the draft puts the offset into the first two | The object is a struct and `off` a field; or it is `volatile`; or the source had a local pointer to it | Declare the struct, or `volatile` | `fn_80101988.c`; `fn_801225FC.c` |
| `lis`/`addi` where the draft has one `li rN,sym@sda21` | Objects of 8 bytes or less are small data | Declare the array without a size | `fn_8014A784.c` |
| `li rN,sym@sda21` where the draft has `lis`/`addi` | The same rule | Declare the true size | `fn_80128FBC.c` |
| Writes to the graphics FIFO come before table loads, where the original has the loads first | With a constant address the compiler can't tell the FIFO from your data | Use a symbol, `extern volatile Pipe GXWGFifo[]`, and give its address in the linker script | `fn_801A411C` in `fn_801A256C.c` |

Try it **without the local pointer** too. Writing the global, or `&e->field`, out at each use often gives the copies
that the original has, because the compiler makes them itself.

### 3.4 Order of stores

- **A store that is the last use of a register tends to come first.** A store that leads a run in the original is often the
  last statement in the source (`fn_80126350.c`).
- **Read the source order from the constants.** `li`/`lis` and the constant pool follow first use, even where the stores have
  been moved.
- **Keep the floats in pool order** and move only the integer stores among them.
- **Fix the stores *after* a call before you worry about the arguments before it.** They can move together
  (`fn_80130604.c`).
- **One zero register for fields of different widths:** write the widest store first (`fn_80051CE4.c`, `fn_8004401C.c`). This rule fits
  the cases on record; it was not read from the compiler.

Flags changed in two statements become one load and one store, but keep their own instructions:

| Original | Source | Example |
| --- | --- | --- |
| `ori` 0x8000, then `oris` 3 | `f \|= 0x8000; f \|= 0x30000;` | `fn_80137918.c` |
| Two `rlwinm`, one bit each | Two `&= ~bit` statements. One combined mask gives `and` | `fn_8000CEC4` in `fn_8000C8E4.c` |
| `lhz; rlwinm; sth` | `&= ~bit` on an `s16`. A `u16` gives `andi.` | `fn_8004DFE0.c` |

### 3.5 Loops

| Symptom | Fix | Example |
| --- | --- | --- |
| A pointer that steps, with a counter | A plain `for` over `p[i]`; the compiler makes the pointer | `fn_8011B2FC.c` |
| `cmpwi n,999; bgt` in the body, entered by `b TEST` | `for (n = 0; n < 1000; n++) { if (p == NULL) break; ... }` | `fn_800DBE2C.c` |
| `b` at the bottom, exit test at the top | Put the `break` in an `else`: `if (c) { ... } else { break; }` | `fn_80007970` in `fn_8000783C.c` |
| Counts down with `mtctr`/`bdnz`, and the "found" block stays inside the loop | `do { if (...) { ...; break; } } while (++i < N);` | `fn_800C3294.c` |
| The draft copies the early exit test in front of the loop | Leave with `return;` if nothing follows the loop | `fn_800F9DD4.c` |
| The original clears an array from first to last, the draft from last to first | Make the counter unsigned | `fn_80126138.c` |
| `cmplw` on the end pointer, the draft has `cmpw` | The same. The counter is gone but leaves its signedness behind | `fn_800B38EC.c` |
| No counter at all, only a pointer compare | Take the element's address in the first statement of the body: `p = &t[i];` | `fn_80122AB8.c` |
| The draft moves `i == N - 1` out of the loop | Make the counter unsigned, so that the exit test is a different compare | `fn_8011E9C8.c` |
| A loop with a constant count ends in `cmpwi N; blt` | The bound was a variable, set where it was declared | `fn_8009FCA0.c` |
| A constant that is used once is loaded before the loop | It had a second use in a store that was removed: `v.x = f() * 15.0f; v.x = 10.0f;` | `fn_80051368` in `fn_80051270.c` |
| Constants are loaded again on every pass | The loop was a label and a `goto`; GCC doesn't treat that as a loop | `fn_800F93F8.c` |

### 3.6 Switches

- **The tree of compares starts at the wrong value:** a case is missing. Add an empty `case N: break;`. It shapes the tree and
  leaves nothing else (`fn_80036BBC.c`). A case that shares the body of `default:` counts too (`fn_8000A99C.c`).
- **`cmpwi 3; bgt; cmpwi 2; blt`** is `case 2: case 3:`. The expression `x >= 2 && x <= 3` becomes one unsigned check
  (`fn_8009D4CC.c`).
- **A pointless unsigned check of the lower bound:** `switch ((u32)x)` with `case 0: default:` (`fn_800A80E4.c`).
- Inside a case the compiler knows the value, so `= 0` in `case 0` stores the switch register.
- Blocks are in source order. A case out of numeric order was written that way.

### 3.7 Tests

| Symptom | Cause and fix | Example |
| --- | --- | --- |
| `lwz; clrrwi 16; cmpw` against a `lis` constant | Two tests of neighbouring bytes: `a->x == 0x4C && a->y == 1`. The struct needs a 4-byte-aligned member | `fn_8007F4C8.c`, `fn_800519CC.c` |
| The same tests kept apart | They were nested `if`s | `fn_800D9354.c` |
| One range check, `addi; clrlwi; cmplwi; bgt`, after another condition | Put the two bounds in brackets: `a && (x >= lo && x <= hi)` | `fn_801511D0.c` |
| `cror cr7un,cr7eq,cr7gt; mfcr; clrlwi 31` for a flag | `if (x >= 2) flag = 1; else flag = 0;`. `flag = x >= 2` becomes `x > 1` | `fn_80067B04.c` |
| `andc` for a newly pressed button, but the wrong registers | Try `(now ^ before) & now & bit` against `now & ~before & bit` | `fn_801AD708.c` |

### 3.8 Floats and conversions

**The pool shows whether the source was signed.** Signed integer to float uses `xoris` and the double 0x4330000080000000.
Unsigned uses 0x4330000000000000.

| Symptom | Fix | Example |
| --- | --- | --- |
| A `u8` field converted the signed way | Use it directly in the float expression | `fn_800BD7F0.c` |
| The unsigned way | Cast it to `(u32)` | `fn_8009B300.c` |
| `cror` before a float branch | The source has `<=` or `>=`. `<` and `>` need only a branch | `fn_800DEB10` in `fn_800DE9A4.c` |
| Two constants added at run time | Two statements: `e->f = 17.0f; e->f += 5.04f;`. One expression is worked out by the compiler | `fn_80104020.c` |
| A constant at the very end of the pool, which is not where it is used | It was worked out late: `x = 1.6f;` and later `x *= 1.25f;` | `fn_800A0A24.c` |
| `fadds` with a negative constant | `x + -160.0f`. The sign stays as written | `fn_800BEDA0.c` |
| `fadds f2,f2,f2` | `* 2.0f`. There is no 2.0 in the pool | `fn_8000FEE0` in `fn_8000FA10.c` |
| The constant is loaded once for each sign of an absolute value | `(x < 0.0f ? -x : x) > K` | `fn_800A407C.c` |
| A whole block with a call appears twice, once with `fneg` | An `ABS(x)` macro whose argument contains the call | `fn_8002B338.c` |

Compare bit patterns, not decimals. 0x3FCCCCCC is not `1.6f`, which is 0x3FCCCCCD.

### 3.9 Stack frame

- Locals of the whole function get their places in the order they are declared.
- A struct passed by value needs a temporary place. The next named local may take it over.
- Two copies of the same block, each with its own matrix on the stack: declare one at the top of the function and the other inside
  its block (`fn_80091590.c`).
- An unused array still takes space. newlib's unused `char expstr[7]` decides the frame of `_vfprintf_r.c`.
- An address set up long before its only use (`addi r27,r31,44`) can be a local pointer assigned early (`fn_800C35F4.c`).
- A struct filled from parameters just before a call may have been one initialiser: `T m = {a, b, {x, y, z}, 0};`
  (`fn_800E6EAC.c`).

### 3.10 Registers

Last, when every instruction is there and in order.

**The model**, from GCC 2.95.3's source:

- Order: r0, r9, r11, r10, r8 ... r3, then r31 downwards; f0, f13, f12 ... f1, then f31 downwards.
- Within a block, values with more uses and shorter lives choose first. On a tie, the one created first.
- Many values can't have r0, because it is not a valid base register.
- Values that live across blocks are ranked separately. There the rule is only a hint.

**What to change:** uses and lifetimes, not names.

- Reuse one variable. `n = f; n /= 60;` keeps both in one register (`fn_80082DB4.c`). The same for `id = value % 10; id += K;`
  (`fn_8011F584.c`).
- One function-wide pointer for two similar loops, if their saved registers are rotated (`fn_801AA6A4.c`). In other
  functions one variable per block was right. Try both.
- Swap the declarations of two initialised locals. The `lis` of the one declared first comes first (`fn_800F8D7C.c`).
- Split a sum or product over two statements on the same field: `e->f = a * 2.0f; e->f *= 0.5f;` (`fn_8005E26C.c`).
- As a last resort, `do { ... } while (0)` makes the uses inside count more. That is a matching aid (`fn_800D94E0.c`).

Details: [gcc295_alloc_order.md](gcc295_alloc_order.md).

### 3.11 The C library and libgcc

- The C library is newlib and the helpers are libgcc's. Start from the public source of the right age.
- **`va_start`** copies a 12-byte block, so `printf` and `sprintf` have it twice on the stack (`include/newlib_stdarg.h`).
- libgcc's 64-bit division needs its table as small data (section 2, `-G256`).

## 4. Constants show where source files begin and end

### ProDG

**Strings are stored once per file, floats once per function.** So:

- two functions that share one string are in the same file;
- the same string at two addresses means at least two files (`tools/tu_finder.py`);
- a shared float value means nothing;
- constants for `GameVec3 v = {...}` appeared once per file in the cases seen (`fn_800D3BBC.c`).

**Alignment.** A pool that holds a double starts on 8 and is padded to 8. One without is aligned to 4 and not padded.

| Symptom | Meaning or fix | Example |
| --- | --- | --- |
| Your pool ends 4 bytes too far, over the next function's constant | Join functions until the pool ends on 8. Or let the last constant belong to the next file and read it by name | |
| Pools follow each other without padding, and one holds a double | Probably one file | |
| A float with 4 bytes of padding after it, and only a float next | A new file starts there | the borders around `fn_800C7C40.c` in `config/GVJE08/splits.txt` |
| A constant comes too early in the pool | A variable was set at its declaration, `f32 angle = 0.0f;`, and that value is never used | `fn_8019B58C` in `fn_8019AB3C.c` |
| The order of constants differs from the order of the stores | The pool shows the source order | `fn_80085334` in `fn_80085064.c` |
| The link reports an undefined `lbl_...` for a lone zero | A solved neighbour reads it by name. Write the literal `0.0f` there, so that its file owns the word | |
| A single unused float after a pool | Most likely the constants of a function that the original linker dropped | |

### CodeWarrior SDK files

- Constants are in `.sdata2`: literals in order of first use, named ones where they are defined.
- A second 0x4330000080000000 marks the next file.
- **Functions that the original linker dropped still shaped the pool.** If shared constants are in the wrong order, write the
  dropped function in front of the live ones; your link drops it again. If only a dropped function used a constant, define it as a
  named global in the right place. Nothing can check the body of such a function, so say so in a comment, as
  `src/dolphin/mtx/quat.c` does.
- Two unused pairs of 0.5 and 3.0 come from the inline `sqrt` in `math.h`, in a file that never calls it
  (`src/dolphin/ax/AXVPB.c`).

## 5. CodeWarrior

### 5.1 Registers

CodeWarrior's allocator colours a graph. These rules come from public reconstructions of the compiler (doldecomp/mweppc,
JackPriceBurns/mwcc, PrimeDecomp/mwcc-tools) and agreed with small tests on 1.2.5n and 1.3.2:

- Values are numbered: parameters, named locals, temporaries.
- **29 is the limit.** A value that is alive together with 29 or more others chooses before all short-lived ones.
- Scratch registers go lowest first, saved ones from r31 down.
- **A copy that the compiler merges away still counts** toward the 29. That is how you change the result.

| Symptom | Fix | Example |
| --- | --- | --- |
| All right, but the first parameter and a loop counter are at the wrong end of the saved registers | Add or remove a local that only carries a value into a call: `inputs = dl->inputs; memset(inputs, 0, n);` | `src/dolphin/axfx/reverb_hi.c` |
| One long-lived value has 28 neighbours and needs 29 | Chain an assignment: `word = s->bits = *s->next++;`, with a second definition of `word` on the other path | `src/hvqm4/fn_801F20A8.c` |
| Two saved registers swapped | Compare the types of arguments and parameters. A variable that is converted at a call ranks first | `src/hvqm4/fn_801F3148.c` |
| Same instructions, saved registers permuted, nothing near the limit | Declare the locals in the order of the original's registers | `src/hvqm4/fn_801F0520.c` |

Declaration order set the registers in many codec functions (1.3.x). In the SDK's reverb (1.2.5n) it did nothing until a value was
at the limit. If a few orders change nothing, stop. About 60,000 declaration orders of `fn_801F20A8` found nothing; the second row of
the table solved it.

### 5.2 Spelling

| Symptom | Fix | Example |
| --- | --- | --- |
| The original keeps `&s->buf` in its own register, the draft folds it into offsets | Take a `void*` parameter and convert it inside the inline helper | `src/hvqm4/fn_801F20A8.c` |
| Two registers and a few instructions swapped, and no order of statements helps | Write one bit field mask first, `(x & 0x7C0) >> 6`, and the others shift first. The extra instruction is removed late, but takes a slot while instructions are ordered | `src/hvqm4/fn_801F29C8.c` |
| `srwi` where the draft has `rlwinm`, storing `x == 2` to a byte | Store through an `s8`, with an unsigned comparison | `src/hvqm4/fn_801F4164.c` |
| Stores in falling address order | One chain: `a = b = c = 0` | `src/dolphin/mix/mix.c` |
| A small static function is called in the original and inlined in yours | A dead `if (0) { OSReport(NULL); }` in it, probably where the debug library had a check | `src/dolphin/seq/seq.c` |
| The frame grows with the number of inlined calls | Change the inlined helper's return type. Each call reserves a place of that size | `src/dolphin/mix/mix.c` |
| A pointer in the wrong register whatever you declare | Drop the local and write `state->planes[i].x` each time | `src/hvqm4/fn_801F17F0.c` |

**Write the library's small inline helpers first.** In the codec, registers came out right only when helpers such as `getBit` and
`decodeHuff` existed. When progress stopped, a helper was usually missing or a type was wrong.

### 5.3 SDK libraries

- Take whole files. Their data is reached from one base address, so half a file rarely links.
- Write only the functions that are in the game, and keep the constants of the others (section 4).
- The linker drops a function that nothing calls, and everything after it moves. If the original has such a function, use
  `#pragma force_active on` (`src/dolphin/axart/axart.c`).
- An `inline` function has no copy of its own. If the original has one, make it an ordinary function.

## 6. Linking ProDG objects with CodeWarrior's linker

Other ProDG games built with the usual dtk project layout may meet these. None was tried.

| Symptom | Cause | Fix |
| --- | --- | --- |
| Every small constant is reached through the wrong register | ProDG used r13 for all small data; CodeWarrior's linker uses r2 for `.sdata2` | `_SDA2_BASE_ = _SDA_BASE_` in `config/GVJE08/ldscript.tpl`, and `tools/prodg_sda_fixup.py` after the link. Safe only if the original never uses r2 as a base |
| A clash with the original's definition of a global | ProDG emits uninitialised globals as COMMON | Keep them `extern` until the file's data is placed |
| Strings and constants of an unused function are missing | CodeWarrior's linker drops them together; the original linker kept the data | `tools/patch_object.py --keep-data`, or `#pragma force_active on` |
| A section starts 4 bytes late | The tools align it to 8, the original had 4 | Patch the object's alignment (`section_align` in `configure.py`) |
| The splitter turns a number into an address | The number looks like one | An entry under `block_relocations` in `config/GVJE08/config.yml` |

More: [prodg_toolchain.md](prodg_toolchain.md).

## 7. Was it assembly?

Settle this before hunting for a compiler. Signs, from SN Systems' debugger stub ([sn_debugger_stub.md](sn_debugger_stub.md)):

- addresses of the program built with `lis` + `ori` (compilers use `lis` + `addi`): 28 of the stub's 98 functions, and no compiled
  function here;
- the return address kept in a register other than r0, such as `mflr r30`;
- a base register that is used but never set or saved;
- a routine that falls into the next one, or jumps into the middle of another;
- SPRG, SRR and MSR instructions.

Traps:

- **An exported name is weak evidence.** The stub exports `InitMetroTRK` only so that the SDK links.
- **Compiled functions can sit in between.** Check each beginning.
- **Single functions inside a C library file can be assembly.** In the SDK's audio effects the signs were `mcrxr`, branch hints
  (`bne+`), paired singles and hand-saved float registers. Write those as `asm` functions with `nofralloc`, next to the C
  (`src/dolphin/axfx/chorus.c`).
- In an assembly file, give every entry point its own symbol. The bytes are right without it, but the report is not.

## 8. When the right compiler doesn't exist

The math library is newlib's. With the ordinary compiler it had the right shape and stubborn small differences everywhere. What
solved it, in order:

1. **Flags.** `-msafe-sda` moves the float pool to `.sdata`; `-mstrict-align` keeps a small float array in memory; `-fno-builtin` turns off
   built-in functions; `-G1024` moves the tables to `.sdata2`, but only arrays with an explicit size. With these, the ordinary compiler
   matches 10 of the 35 functions.
2. **Read the rest as constants inside the compiler.** Selects without branches (`subfe`/`nand`) mean it thought branches
   expensive. A different order of float instructions means another latency table.
3. **Change those constants in a copy of the compiler and test.** `tools/prodg_libm.py` makes the copy during the build, and
   `tools/prodg_libm/libmcc.c` lists the differences: branch cost 3 instead of 0, longer latencies for compares and float
   operations, 64-bit integers allowed in float registers, and one count used to rank registers.

The first three are GCC 2.95's stock values. The copy is a reconstruction; SN's real build has not been found.

To recognise such a library: count the functions that contain both `subfe` and `nand`. The game has none; the math library has
three.

Keep every constant of a library file in the order of its declaration, also those the code never reads.

## 9. Ask the compiler

**ProDG** writes a dump after every pass with `-da` (`tools/rtl_dump.py`):

| Question | Dump |
| --- | --- |
| Why this order? | `.sched` before registers are assigned, `.sched2` after |
| Why this register? | `.lreg` within one block, `.greg` for the rest |
| Why was a constant moved out of the loop, or not? | `.loop`, with its instruction counts |
| Where does this copy come from? | `.gcse` |

`tools/prodg_sched.py FILE.c` reads the scheduler's trace and names the rule that decided a swapped pair. The rules, in order:

1. the longest path to the end of the block, counted in latency;
2. before register assignment: fewer registers made live;
3. whether it has to wait for the instruction just issued;
4. more instructions that depend on it;
5. original position.

Two instructions are issued per cycle, but only one load or store.

**CodeWarrior** was run under a debugger to print its graph and the order of colouring. That tool is not included, because
the public script it was based on has no licence file. Section 5 has what it showed.

**Use tiny test files** to see how one expression compiles.

**decomp-permuter works with ProDG**: [prodg_matching_guide.md](prodg_matching_guide.md), section 4a. Judge its results with a real comparison, not by its
score. One candidate with a good score had 37 of 60 instructions right, while the draft it started from had 57.

## 10. Matching aids

Register pins, empty `asm` statements and dead statements reproduce the output. They say nothing about the original.

- Treat one as a near miss with a label. In this project, several disappeared once a type or prototype was corrected.
- Take the pins out of an old draft before you continue with it.
- Say in the source that it is an aid.
- ProDG names float registers `fr0` to `fr31` in a pin, not `f0`.

238 of the 3,928 C files in `src/game` still have at least one pin or empty `asm`.

## 11. Advice that turned out wrong

You may meet these in older notes, here or elsewhere:

| Claim | What holds |
| --- | --- |
| ProDG shifts or reverses the mask bits of `rlwinm` | No. PowerPC counts bits from the top: bit n is C bit 31 - n. `rlwinm r0,r0,0,24,20` is `x &= ~0x700` |
| `mflr r0` first means CodeWarrior | For 1.2.5n. Not for 1.3.x |
| `crclr` means the callee has no prototype | It can also be variadic |
| The place of a float parameter doesn't matter | It doesn't change registers, but it changes the order in which arguments are prepared |
| CodeWarrior orders instructions first and assigns registers afterwards | It orders them twice, before and after |
| Try a memory barrier first when only the order differs | The two functions given as examples for this match as plain C now |
| The graphics FIFO is a struct at a constant address | Use a symbol (3.3) |

## 12. Not settled

- Whether other ProDG games use the same version, flags and math library was not tested.
- `fn_800A2464` (in `fn_800A214C.c`) changed when one or eleven constants came before it in the file. The guess is that the
  compiler's internal label numbers grew by a digit. Nobody checked.

The full log, with 367 one-line findings from the last run and the longer entries before it, is in
[TECHNIQUES.md](TECHNIQUES.md). It was written as the work went on, so early entries can be wrong. Section 11 lists the main ones.
