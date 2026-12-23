# Techniques

Register of matching techniques found while decompiling GVJE08, newest at the top. One entry
per discovery, four fields. The entries were written by AI coding agents as they worked.

Format:

    ## <name>  (<date>, first used on <fn>)
    - Symptom: <what the target binary does / what the draft does wrong>
    - Cause: <compiler/toolchain behavior behind it>
    - Fix: <the C spelling / tool / procedure>
    - See: <example functions, scripts, docs>

---

## Landing units the gate does not take: things that cost a build each (2026-12-23, first met on __va_arg and src/libsn)
- Symptom: a unit that matches byte for byte in isolation fails the link, the hash or the report once it is in the
  build.
- Cause and fix, one per case:
  - **A CodeWarrior function nothing calls is dropped by the linker** (`__va_arg`: .text came out 0xF4 short and every
    later address moved). Wrap it in `#pragma force_active on` / `reset`, as other SDK files here do for data.
  - **dtk rewrites `symbols.txt` when it splits.** Once fn_801C46E4 is named `__init_cpp`, dtk adds `_ctors` as a
    label at 0x80257C90 by itself; naming that address `_ctors` by hand makes it stop ("Multiple symbols with name
    _ctors"), and a source that refers to `_ctors` crashes mwld (internal linker error), so the source says
    `lbl_80257C90`. Build twice in a private copy and commit `symbols.txt` as the second build leaves it, or main is
    left with uncommitted changes after the import.
  - **In an assembly unit every byte needs a function symbol**, and so does every place that is entered from another
    routine. The report compares functions by name and relocations by symbol: `bl .L_send_text` into the middle of
    fn_801B1088 linked to the right bytes, but the report had `fn_801B1088+0x24` there and counted two routines as
    different until the entry became `fn_801B10AC`. `tools`-free check: compare `build/GVJE08/obj/UNIT.o` with
    `build/GVJE08/src/UNIT.o` using `objdump -dr`.
  - **A request with a relaxed check must not go through the shared landing queue.** Whichever worker holds the lock
    imports everything queued with its own, unrelaxed checks; a relink of linked units was refused that way. Import
    it directly under `build/build.lock` instead, with the same build, hash, audit and strict check.
  - **A unit in `.init` needs its section named**: `.section .init, "ax"` in assembly, `__declspec(section ".init")` on
    a CodeWarrior function. `__start` loads linker symbols with `lis`/`ori`, which dtk can't express, so those stay
    numbers (`block_relocations` in `config.yml`).
- See: src/Runtime.PPCEABI.H/__va_arg.c, src/dolphin/os/__ppc_eabi_init.cpp, src/libsn/sn_stub_2_commands.s,
  src/libsn/crt0_start.s, src/dolphin/os/__check_pad3.c, docs/sn_debugger_stub.md (section 14).

## libsn is plain ProDG with `-G0`, and only some of its globals are volatile (2026-12-23, first used on fn_801B3840)
- Symptom: SN's debugger/DVD library (0x801B3284..0x801B40E4) reaches every global with `lis`/`@ha`, never through r13,
  and loads the same global two or three times in a row. Seven of its functions had been linked only with blocks of
  inline assembly standing in for the code.
- Cause: the library was compiled with the game's compiler (3.8.1, `-O2`) plus `-G0`, and some of its globals are
  `volatile`. It is not the libm build: that one makes `if (x > K) return A; return 0;` branch-free, and fn_801B3C44
  has the branch.
- Fix: `Object(Matching, "game/FN.c", extra_cflags=["-G0"])` and natural C. Don't declare globals as arrays to get the
  `lis` form; the flag does it.
  - Volatile: lbl_80316B08, lbl_80316B10, lbl_8024AFD0. Plain: lbl_80316B00, lbl_80316B04, and the globals of
    0x801B3C44..0x801B4028. If volatile accesses come out in strict source order where the original interleaves them
    with other accesses, drop `volatile` from one symbol: a plain access may be scheduled past a volatile one, two
    volatile accesses never swap.
  - A clamp that loads its constant twice is an if/else that assigns in both arms (fn_801B3310).
  - `li n; mtctr; stb 0(r9); addi r9,r9,1; bdnz` is a counted loop with a walking pointer, `*p++ = 0`; `p[i] = 0`
    gives `stbx`.
  - A constant kept in a local that is set before a loop and used after it is not folded at the use (`li 16; slwi 8`).
  - `tools/prodg_sched.py` compiles without `-G0`, so its trace is not this library's unless the flag is added.
- See: src/game/fn_801B3310.c, fn_801B353C.c, fn_801B3840.c, fn_801B3894.c.

## Tell hand-written assembly from compiled code before trying to match it (2026-12-23, first seen at 0x801B0340)
- Symptom: a region labelled as a known library (here "MetroTRK") matches none of that library's functions, and no
  compiler setting gets close.
- Cause: 0x801B0340..0x801B3124 is SN Systems' own debugger stub, written in assembly. It only exports
  `InitMetroTRK` and `EnableMetroTRKInterrupts` so that Nintendo's SDK links.
- Fix: look for these before choosing a compiler: a base register that is used but never saved (r31 here), the return
  address kept in a register (`mflr r30`), addresses loaded with `lis`/`ori` (compilers use `lis`/`addi` or `@l`
  displacements), SPRG, SRR and MSR instructions, a `bl` with no frame, a plain `b` into another function. Compiled
  code inside such a region still shows its compiler: `stwu` first is ProDG, `mflr r0; stw r0,4(r1); stwu` and
  `addi rX,rY,0` for a register copy are CodeWarrior (fn_801B3188 is its `__va_arg`).
- See: docs/game_file_map.md ("Code regions").

## ProDG: what decided the 33 largest functions (2026-12-23, fn_80051CE4 and 32 others)

One line per finding; each function named is an example.

- **Store order, constants reused.** In a run of stores, the store that is the LAST use of its constant's register is
  issued before stores whose constant is used again; inside each group source order holds. Read the source order
  backwards from that (`fn_8002F854`, `fn_801128E0`). A `field |= n` that comes first in the original can be the last
  statement in the source (`fn_8010A748`).
- **Store order, long runs.** Keep float-constant stores in constant-pool order and permute only the integer stores
  among them; look first at the same block in a linked neighbour (`fn_8010A748`, `fn_8001A168`).
- **One zero register for `u8` and `s16` stores:** write the `s16` store first (`fn_80051CE4`).
- **Two argument moves swapped before a call:** give the callee its real return type, even if ignored (`fn_80039A30`).
- **A field loaded before a struct copy's stores:** read it into a block-scoped local declared before the copy
  (`fn_801436CC`).
- **A field loaded before a `sin`/`cos` call and added after it:** `f64 y = p->y; p->y = y + fn(...) * k;` with an `f64`
  local per field, `y` on the left (`fn_801399C8`).
- **A float temporary in f1 that no call takes:** one function-scope `f32` that is also assigned a float call result
  elsewhere (`fn_8001D398`).
- **Pointer register swapped with a constant's in one of two similar blocks:** declare the pointer inside each block
  (`fn_801053C0`). A call result copied into the register an entry-time load used: one local for both (`fn_801578C0`).
- **FP registers of a compare swapped** in `if (a && !(x < C))`: nested ifs with the else value repeated
  (`fn_8003A370`).
- **`lha r0; mr r30,r0; cmpwi; ble; li r30`:** `if (g->f > 99) n = 99; else n = g->f;` with the field read twice
  (`fn_8010EDCC`).
- **`c ? A : B` against `if`/`else`** stored to a stack field give the same store but different code around it and
  different tail merging; both occur in one function (`fn_800324C0`).
- **`lis` in the entry block for a constant used only in a late loop:** a dead `f32 x = 0.0f;` initialiser
  (`fn_8019B58C`).
- **A loop invariant the original recomputes inside a conditional:** assign it there to a function-scope variable that
  is also assigned in another block (`fn_801AE72C`; the `.loop` dump of `rtl_dump.py -da` says why).
- **`lwz; clrrwi 16; cmpw` against a `lis` constant:** two adjacent `u8` tests, `a->x == 0x4C && a->y == 1`
  (`fn_8007F4C8`).
- **Interleaved float and int parameters:** for one callee, sweep the placements of the floats among the ints and keep a
  prototype that fits every caller in the file (`fn_8003ECA0`).
- **Straight-line lists of calls with constants:** generate the C from the `show_asm.py` output with a short script
  (`fn_8011612C`).
- **Linking.** `decomp.py add` skips (it prints `SKIP` and puts the config back) when the file defines a placeholder
  under its `lbl_` name, or when the next pool starts with 0.0f, which it takes for padding. Then add the splits block
  and the `Object(Matching, ...)` line by hand. A pool with an int-to-float double needs an 8-aligned end too: merge
  forward, or define the next function's first constant as a placeholder (`fn_8001C094`).

## ProDG: findings from the landing run, one per function (2026-12-23)

As the workers reported them: symptom, then fix. Search this list for the instructions you see. `VJ` is `tools/landing/vj.py`.

- `fn_800C1B68`: Symptom: one vector is copied into two stack structs before a call with a single set of loads, and the second copy's first-word store comes out too early (`stw r0,40(r1)` ahead of the `lwz` of y). Fix: write both copies from the original field (`end = p->v; table.offset = p->v;`) instead of copying the first copy (`table.offset = end;`) or chaining the assignments, and try both orders of the two statements.
- `fn_8012E5C4`: Symptom: two flag words of one struct are updated in a row, the word with two cleared bits (two rlwinm) is loaded and stored first in the original, but the draft stores the other word first. Fix: write the single-bit update of the other word before the two separate `&= ~bit` statements; one combined `&= ~(a|b)` gives `li`/`and` instead of two rlwinm.
- `fn_80193110`: Symptom: right after a conditional constant is stored to a stack struct field (`v.y = c ? A : B`), a load through a pointer comes one slot late, after the next constant's load, and the compare's FP registers are swapped. Fix: write that store as `if (c) v.y = A; else v.y = B;`, because each arm then holds its own store during scheduling and the two are only merged afterwards, so the load no longer waits on the store.
- `fn_800AC8B8`: Symptom: after an if/else that computes a field, the shared clamp tail (`if (p->f < 1.0f) p->f = 1.0f;`) compares against a constant register loaded before the branch, while the draft reloads the constant (and, with a plain if/else, the field too) after the join. Fix: write the clamp inside both arms; CSE then keeps the constant and the field value along each path, and cross-jumping merges the two copies into one tail.
- `fn_800C0560`: Symptom: several switch cases each end in `x->flags |= n` plus float stores, and the original shares one final `stw` of the flags across cases while the draft emits separate ones. Fix: write the `|=` as the last statement of every case; the scheduler still puts its `lwz` first, and the common `stw` then cross-jumps.
- `fn_800C2790`: If `addi rN,rP,1 ... mr rP,rN` appears around `*p++` in several unrelated blocks where the original has a plain `addi rP,rP,1`, gcse's PRE is saving `p + 1` because one switch case ends in its own copy of a `*p++ = ...` that also exists in a shared tail. Write that statement once and `goto` it from the case; the saved copies disappear and the scratch registers of `andi.`/`and.` elsewhere in the function fall into place too.
- `fn_800A29A8`: Symptom: of two identical if/else-if chains of calls, the original keeps the FIRST copy (later branches jump back to it) and each chain's last arm shares only the final `bl`, while the draft keeps the later copy and merges the arms whole. Fix: end each chain with its own `return 1;` after the whole if/else (not inside the arms, and not one shared return at the end); likewise, if only the registers of a pointer updated under `if (a || (b && c))` are swapped, write `if (a) p->f |= n; else if (b && c) p->f |= n;`, which merges to the same code but gives the pointer more uses.
- `fn_8004A1D0`: Symptom: in a run of field stores on a new object, the integer stores (`|=` flag, 32-bit constant, s16 -1) come out before the float stores, with the `li -1` last and registers rotated. Fix: write the `|=` and the 32-bit constant store first, then the float stores in pool order, and the s16 -1 store as the last statement.
- `fn_801A7560`: Symptom: an `addi rN,rN,1` for a counter (or a small `li` for another local) sits on the wrong side of the next `bl`, although the counters are all updated together after a run of calls. Fix: the scheduler hoists those independent updates to the front of the run and, on a tie, issues them in statement order, so permute the trailing `map++; stage = 2; coord++;` statements to follow the order they appear in the original rather than moving them between the calls.
- `fn_8001B1B4`: Symptom: two if/else-if arms end in the same call sequence and the draft is a few instructions too long, because ProDG's tail merging leaves the first call's argument setup (`lis/addi/mr`) duplicated in the arm that has an extra statement such as `state92++`, while the original branches to the very start of the shared block. Fix: write the shared block once in the second arm and `goto` a label at its start from the first arm.
- `fn_8005C608`: Symptom: the original stores a two-way constant to a struct field and reloads it at once (`stb r0,0x93; lbz r0,0x93`), but a draft with `e->f = c ? 1 : 2;` is one instruction short because it reuses the register. Fix: write `if (c) e->f = 1; else e->f = 2;`, which still merges to one store but makes the next read of the field reload it.
- `fn_800AB2D0`: Symptom: a switch tree tests two adjacent case values separately (`cmpwi 2; beq L; cmpwi 3; beq L`) although both branch to the same block. Fix: write the two cases with duplicated bodies instead of stacked labels (`case 2: case 3:`); the compiler merges the identical code afterwards but keeps both tests.
- `fn_80159A3C`: Symptom: before a call that passes a just-incremented u8 field, the original has `lbz r9; addi r9,r9,1; clrlwi r5,r9,24; stb r9`, but a separate `e->state91++;` statement followed by `fn(e, e->state90, e->state91)` loads and increments directly in r5. Fix: put the increment in the argument, `fn(e, e->state90, ++e->state91)`.
- `fn_80104020`: Symptom: the original loads two float constants and adds them at run time (`lfs f13; lfs f0; fadds f0,f13,f0; stfs`), while `x = 17.0f + 5.04f` folds to one constant. Fix: write two statements on the field, `e->f = 17.0f; e->f += 5.04f;`; the first store is removed but the addition is not folded.
- `fn_8014A784`: Symptom: the address of an extern table passed to a call comes out as one `li rN` (small data) instead of `lis`/`addi`, leaving the draft one instruction short, because the table was declared with a known size of 8 bytes or less. Fix: declare it with no size (`extern T lbl_X[];`), which brings back the `lis`/`addi` pair.
- `fn_800DBE2C`: Symptom: a pointer-chain walk with a counter cap that enters with `lwz r0,OFF(e); li n,0; b TEST`, has `mr next,r0; cmpwi r0,0; bne LOOP` at TEST and `cmpwi n,999; bgt` in the body (also in fn_800DC5D8, and probably fn_800DCA78), while a `while (e->link) {...; if (++n > 999) break;}` draft comes out 3 instructions short. Fix: write `for (n = 0; n < 1000; n++) { if (e->link == 0) break; e = e->link; }`, and where a tested field is saved with `lwz r0; mr rX,r0; cmpwi r0,0` for a compare after the loop, hold only its base pointer in a local and read the field twice (`p = a->entity; if (p != NULL && p->owner != NULL ...) ... if (p->owner == e)`), which makes gcse insert the copy.
- `fn_80065124`: Symptom: before an indirect call through a handler table, a pointer is loaded into r4 (your draft uses r11 or r9) although only r3 is visibly set as an argument, and older drafts needed an asm("r4") pin. Fix: that pointer is the handler's second argument, so write `table[p->state](entity, p)`; the register then falls out without a pin.
- `fn_801332D0`: Symptom: a long run of `global->field += ...` updates is right except that the global's pointer sits in r10 where the original has r9 (and the constant's `lis` takes the other register). Fix: drop the local copy of the global pointer and write every access through the global itself (a cast macro such as `((CameraWork *)lbl_803381B0)->x` is enough); the compiler still loads it once.
- `fn_8009DA7C`: Symptom: every instruction matches, but in one block of float copies the register of a constant used in a division (`1.0f / 40.0f`) is wrong and shifts the copies' registers (f13 where the original has f10). Fix: write `p->f = 40.0f; p->f = 1.0f / p->f;`, because that dead store is removed only after register allocation and so lengthens the constant's life; then try the order of the unrelated stores in the block (here `state = 1` had to come first), which changes the registers even when the final instruction order stays the same.
- `fn_80054530`: Symptom: right after `x->f = c ? A : B;` the next statement's field loads are scheduled too late (they wait for the store), while the original issues them at once after a single shared `stfs`. Fix: write it as `if (c) x->f = A; else x->f = B;`, because the two stores are merged only after scheduling, so the following loads start their own block.
- `fn_80130604`: Symptom: an argument `li` before a call is a few slots out of place and changing the callee's return type or parameter types does nothing, while the field stores after that call also differ. Fix: correct the source order of the stores after the call first (in fn_80130604, assigning position.z before position.y fixed both the stores and the earlier `li r7,0`).
- `fn_800B2854`: Symptom: after a call, `lwz rX,ptr(self)` for a following `self->ptr->flags |= n` is issued before the `stw` of an earlier `self->flags = (self->flags | a) & ~b`, so it takes a new register instead of reusing the flags one. Fix: write the float-constant store (`self->time = 0.0f;`) before the flags statement even though its `stfs` comes out later, and keep the flags update as one expression in the original's or/and order; the `lfs`/`stfs` pair then fills the memory slots and the pointer load waits until after the `stw`.
- `fn_800127A4`: Symptom: the original hoists a float constant out of a loop into a saved FP register although it appears used only once, and the draft's .loop dump says "life 2, savings 2 not desirable" for it. Fix: the constant has a second use in the loop that was deleted after the loop pass, so add a dead store such as `v.x = f() * 15.0f; v.x = 10.0f;` (likely where a call's float result looks ignored); savings and lifetime both double and the hoist happens.
- `fn_80141728`: Symptom: a call-free case (`timer = 10; state++;`) reloads the switch byte in the original (`lbz r9` again), but the draft reuses the switch register and adds a `clrlwi` at the top. Fix: switch on the byte taken out of its containing word, `switch ((u8)(c->id.word >> 8))`, which still compiles to one `lbz` but is not matched with the later byte read; the `(u8)` cast keeps the compares signed (`cmpwi`).
- `fn_8009B300`: Symptom: a u8 field converted to float has no `xoris` and its pool double is 0x4330000000000000, while the draft emits `xoris r0,r0,32768`. Fix: cast the field to `(u32)` before the float arithmetic, because ProDG otherwise promotes u8 to signed int and uses the signed conversion.
- `fn_8000D71C`: Symptom: a branchless abs (srawi/xor/subf) of a float-to-int result differs only in the register the converted int is loaded into, and the int-to-float stores after it are reordered. Fix: use two statements on one variable, `d = a - b; d = abs(d);`, instead of `d = abs((int)(a - b));` (an `if (d < 0) d = -d;` gives a branch).
- `fn_80082DB4`: Symptom: a float-to-unsigned result divided by a constant sits in one register throughout in the original (lwz r11; mulhwu r0,r11,r0; srwi r11,r0,5), but the draft converts in r9 and puts the quotient in r0. Fix: split `n = (u32)f / 60;` into `n = f; n /= 60;` so the converted value and the quotient are the same variable.
- `fn_800F56A0`: ProDG: the draft gives `mr. r31,r3; stw r3,off(rN)` where the original has `mr r29,r3; stw r29,off(rN); cmpwi r29,0`: replace `p = e->f = call();` (or `e->f = call(); p = e->f;`) with `p = call(); e->f = p; if (p != NULL)`. When the original stores one flags word twice (`|= 0x800`, then `|= 0x10`) but the draft merges both into one store, put a `u8` field copy from the other object between the two statements, because its byte load may alias the first store and keeps it alive.
- `fn_800F5C88`: When `addi rX,entity,off` and `cmpwi entity,0` appear before an `if` that contains a loop but are only used after it, write no locals for them: plain `&entity->field` and `if (entity)` at the point of use reproduced the early placement in fn_800F5C88 (probably GCSE; no pass dump was checked). If the entry block then has a global's load mixed differently into a local table's initialiser copy, and two callee-saved registers are swapped further down, declare the scalar that reads the global before the initialised array; that one move fixed both.
- `fn_80068020`: Symptom: a switch looks like case 1 falling through into case 0, but a fall-through draft reloads the switch field in the shared tail (or needs a local to avoid it), and the strict check reports the two cases' constants in swapped pool order. Fix: write case 0 first and repeat its statements in full at the end of case 1; cross-jumping deletes the earlier copy, which gives the fall-through layout with the field's register reused and the pool in source order.
- `fn_8018E65C`: Symptom: a float field that is loaded early and reused across blocks sits in an argument register that looks unused (f3 here, where the draft picks f13), and a later call seems to take one float fewer. Fix: pass that field as the call's next float argument (the value is already in the register, so no load shows at the call), and confirm the argument count against a linked caller's prototype.
- `fn_800462BC`: Symptom: a chain of float arithmetic on one local has the right instructions, but the original keeps every step in the local's own register (`fsubs f11,f12,f13; fsubs f11,f11,f0; fdivs f11,f11,f13`) while a one-expression draft puts intermediates in f0 and shifts the constant registers. Fix: split the expression into statements that reassign the local (`v = a - b; v -= 250.0f; ... v /= 50.0f; v = v * 0.15f + 0.95f;`); separately, `addi rN,sym@l` and `lfs f31,off(game)` swapped at function entry was fixed by declaring the f32 step local before the player pointer.
- `fn_800F8D7C`: Two `lis` address loads swapped in a loop's preheader, with everything else matching: swap the declaration order of the two loop-scoped pointer locals (`T *a = &arrA[i]; U *b = &arrB[i];`). The `lis` of the pointer declared first is issued first.
- `fn_800DDE20`: Two long-lived floats set in both arms of an if/else come out with f30 and f31 swapped although every instruction is right: assign the one that belongs in f31 first in each arm; the scheduler still emits the pair in the original order, and swapping the declarations alone was not enough. When several small vectors share one y value and the y stores come out too early among the 0.0f/1.0f stores, write all the constant x/z stores first and then the y stores as separate statements (a chained assignment reverses them).
- `fn_8011BCA8`: Symptom: `addi rN,r1,OFF` for a struct passed by address sits in a saved register at the top of the loop body, far from its call, and a `Vec *p = &v;` local gets hoisted out of the loop instead. Fix: pass `&v` directly at the call; the compiler moves the address (and sums like `buffer + used`) to the top of the loop body by itself.
- `fn_800C3C08`: Symptom: both arms of an if end up setting the same saved registers to an embedded array's address and a stack array's address (`mr r30,r29` and `addi r27,r1,0x48` in each arm), and the code after the join uses them, while a draft with a local pointer `m = e->matrix` keeps one register throughout and stores through it. Fix: drop the local and write `e->matrix` (a typed array field) and the stack array by name at every use, so gcse puts the address copies in both arms itself (fn_800C3C08 went from 0.780 to 0.936 with this and with the else-arm locals moved to function scope).
- `fn_800BA894`: Symptom: after a two-way range test (x < 0 ? x < -A : x > A) guarding `flags |= n`, the draft reloads the flags field, while the original reuses the register from the earlier `flags |= m` (`ori r0,r9,m|n`). Fix: write the `flags |= n` statement separately in each arm of a nested if/else; the value is then carried into each arm and the two identical tails are merged afterwards.
- `fn_800DB794`: Symptom: a 0.0f that is only stored is loaded with `lwz`/`stw` through a saved integer register, but the draft uses `lfs`/`stfs` in a saved float register and the other saved float registers are shifted; fix: use one function-scope f32 for two unrelated values with separate lifetimes (here the sum of the shares and the later sqrtf result). Symptom: `clrlwi` lands on the wrong operand of `a->mask & (b->mask & 0xF)`, because combine moves the 0xF to the other operand; fix: write the 0xF on the operand that is NOT masked in the original, `(a->mask & 0xF) & b->mask`.
- `fn_800627D4`: Symptom: a byte field is loaded, incremented and clamped in one non-r0 register (`lbz r10; addi r10,r10,48; cmplwi r10,255`), but the draft loads into one register and adds into r0, which also shifts the register of another value live across the switch. Fix: write `value = e->field; value += 0x30;` with a u32 local instead of `value = e->field + 0x30;`, so load and sum share one variable (fn_800627D4, case 4).
- `fn_800A3350`: Symptom: a call argument that is only a small expression (`20 - i`, passed on the stack) is computed into a callee-saved register that other short-lived values in the block also use, while the draft puts it in a volatile register and orders the setup differently. Fix: assign the expression just before the call to the same function-scope local that held those other values (`n = 20 - i; f(..., n, ...)`), since a separate new local changes the frame and the saved registers.
- `fn_80158554`: Symptom: `crclr cr1eq; bl memset` on a small local struct comes before a local array's initialiser copy, and a memset statement placed after the declarations gives the wrong saved registers (a 0.0f kept in r27 instead of f31). Fix: declare the struct with a zero initialiser (`GameVec3 rotation = {0.0f, 0.0f, 0.0f};`) ahead of the array, because ProDG emits that same memset call for it; separately, if two pool constants around a call are swapped, split the expression (`r.x = f(); ...other assignments...; r.x -= PI;`).
- `fn_8012733C`: Symptom: only the operand order of an indexed load is wrong (`lhzx r0,r11,r9` where the original has `lhzx r0,r9,r11`) on a table reached by byte offset from a header. Fix: give the table row a struct with an array member (`typedef struct { u16 region[128]; } Map; map += row; map->region[i]`) instead of indexing a `u16 *`, `u16 (*)[128]` or byte pointer.
- `fn_80037E74`: Symptom: two identical call tails (`mr r3; li r4; li r5; bl; b`) in the switches of an if arm and its else arm stay separate in the original, but the draft merges them; fix: write the statement that follows the switches (here `if (++x > 3) x = 0;`) at the end of both arms instead of once after the if/else, since the statement itself still merges but the calls no longer do. Symptom: an extra `mr rA,rB` copy of a field in a switch arm written as `case 0: case 2:` with the arm laid out after case 1; fix: write the cases in numeric order as separate cases with identical bodies and let the compiler merge them.
- `fn_800491D0`: Symptom: a float-to-unsigned result (`(u32)(fn_8019D6A4() * 999.0f)`) sits in r11 where the original has r3, and everything else matches. Fix: use one function-scope `u32` for it and for an earlier `fn_8019D630() & 3` switch value; the shared variable takes r3 from the call result.
- `fn_80051368`: Symptom: in a loop holding switch (i), the original hoists one float constant that the draft reloads in place, and a random call's result is ignored just before a constant store; fix: write the overwritten assignment too (v.x = rnd() * 15.0f; v.x = 10.0f;), because the dead store is removed only after the loop pass and its second use of the constant makes the hoist pay. Symptom: a double constant at the very end of the pool used as lfd + frsp, or an int-to-float magic double placed in the pool before its first visible use; fix: multiply by the loop index inside its own case (rnd() * i, i * (rnd() & 3) + 10.0f), which the compiler folds to that case's value.
- `fn_800A4824`: Symptom: a sign-dependent test written as `(x < 0 && a <= b) || (x >= 0 && a >= b)` keeps the first compare in cr7 and emits an extra `cror`/`bns cr7` for the second half, while the original has one `fcmpu cr0; bge` that picks between two compares sharing one body. Fix: write the condition as a ternary, `if (x < 0.0f ? a <= b : a >= b) { ... }`.
- `fn_800D94E0`: Symptom: two pointers set in the entry block and used once in a later block get r30/r31 swapped, because global allocation gives r31 first to another pseudo (here the &local address that PRE hoists before a loop) by a hair of priority, floor(log2 refs)*refs/live length in the .lreg and .greg dumps. Fix: wrap the entry statements, from the first assignment through the first call, in do { } while (0), which counts the pointers' set at loop depth 2 and raises their priority; end the loop at a block boundary, since a loop note inside a block acts as a scheduling barrier and reorders the code after it.
- `fn_80133ACC`: Symptom: each loop preheader has `li rN,1` and the body still multiplies by that register (`mullw r0,i,rN`, `xoris r0,rN,0x8000`), while an s16 or s32 local set to 1 gets folded out of the multiply. Fix: declare the variable s32, assign it before each loop and cast it at each use inside the loop, `i * (s16)k`; the narrowing seems to hide the constant from the early passes, and only the hoisted copy becomes `li` (one assignment at the top of the function gives `extsh` instead).
- `fn_800CFE14`: Symptom: two switch cases end with the same few stores but the original shares only the last ones (`stb; stfs` after a `b`), while the draft shares more or fewer and the instruction count is off by 2-4. Fix: the two tails have different statement orders in the source, so sweep the store order in each case separately (here `flags; 5C; 68; state++` in one and `5C; 68; flags; state++` in the other), using separate assignments instead of a chained `a = b = c`.
- `fn_8010836C`: Symptom: in a run of constant stores plus one `flags |= 0x2080`, no statement order reproduces the `lis` order or the registers, while sibling blocks use `flags |= 0x2000`. Fix: write the OR as two statements (`flags |= 0x2000;` first, `flags |= 0x80;` a few stores later); GCC merges them into one lwz/ori/stw, but the extra statement changes scheduling and register choice.
- `fn_800DA3EC`: Symptom: a store to a far struct field comes out as `addi r9,rE,0x6ec; sth r0,0x80(r9)` where the draft emits one `sth 0x76c(rE)`. Fix: embed a sub-struct at 0x6EC and take its address into a loop-scoped local immediately before the store (`part = &e->part6EC; part->value80 = 0;`); assigning the pointer before the preceding calls instead puts it in a saved register.
- `fn_8010D424`: Symptom: a clamp's constants appear in the code in the opposite order to the pool (-11.0f block first, -22.0f block last, but -22.0f first in .rodata). Fix: write the tests as an if / else-if chain that repeats the -22.0f arm in each branch before the -11.0f arm, instead of one combined && condition; the compiler merges the repeated arms into the last copy.
- `fn_80118BC0`: Symptom: a switch's compare tree is balanced around a different case than the original although every visible case is present. Fix: add an empty `case N: break;` for a value that leaves no test of its own (jump optimisation deletes it) but still counts in the balancing; a range such as 10..11 counts as two nodes, and values tested elsewhere in the function (here `state != 13`) hint at which N is missing.
- `fn_80026184`: Symptom: your draft hoists one or two more float constants out of a loop than the original (extra saved FPRs, larger frame), and the loop calls fn_8019D630. Fix: declare it `u8 fn_8019D630(void)`, as its own definition does, instead of u32, and drop the (int) casts: each call's zero-extend adds an insn to the loop pass's count (compare "real insns" in the .loop dump of rtl_dump.py -da), which stops the extra hoists and is combined away later.
- `fn_800E518C`: Symptom: `li rN,0` for running totals sits after the loop's entry `ble` (in the preheader), and the totals grow by a multiple of a variable each pass; writing them as accumulators set to 0 before the loop puts the `li` before the branch, and adding an `if (n > 0)` guard makes gcse hoist other invariants. Fix: write plain counters and multiply in the comparison (`a += 2; b += 2; if (a * h < b * s) a++;`), so strength reduction creates the totals and their `li` in the preheader.
- `fn_80137918`: Symptom: `ori r0,r0,0x8000` comes before `oris r0,r0,3` for one flag word, while `flags |= 0x38000` gives oris first. Fix: write two statements, `flags |= 0x8000; flags |= 0x30000;`; the compiler drops the first store and keeps the ori/oris order (also in fn_8015709C).
- `fn_8005F4DC`: When the original computes `(rand & 15) + (field + 5)` as two separate sums but the draft emits `rand + 5` and then adds the field, the compiler has reassociated the constant; put each operand in its own s32 local (`random = fn() & 15; base = e->field + 5;`) and add the two locals. When the pool holds a -1.0f earlier than its first visible use and the code there has an `fneg`, write `x * -1.0f` instead of `-x`: it still compiles to `fneg` but creates the pool entry at that point.
- `fn_80081FAC`: Symptom: a flag field is loaded once and stored as `ori r0,r7,0x2000`, then a later block reached from two branches stores `ori r0,r7,0x2004` from the same r7, while a draft using `a < 0 ? a < -k : a > k` reloads the field and ORs only 4. Fix: write nested if / else-if arms that each repeat `field |= 4`; CSE then folds the two ORs in each arm and cross-jumping merges the arms.
- `fn_8002B338`: Symptom: a whole block (a struct copy to a stack local plus a call taking its address) appears twice, once ending in `fneg`, and each copy has its own compare against the same constant. Fix: it is the `ABS(x)` macro with a comma expression as its argument, `ABS((v = table[i], fn(&v))) < C`; an inline helper taking `&v` gave a different frame and registers, and if/else into a local shared the compare.
- `fn_800BF720`: Symptom: both arms of an if/else load a different constant and also repeat the same `addi rN,entity,off`, and the saved registers of two field addresses used by several later calls come out swapped. Fix: write the following statements that use those addresses (here both `rotation += turn(&pos, &target, ...)` steps) in full in each arm, not just the one with the differing constant; the compiler merges the tails and the register order comes right.
- `fn_800FDAE8`: Symptom: a halfword field is loaded with `lhz r0`, then `extsh rX,r0` and `mr rY,r0`, and rY is sign-extended again after a later join, while a local s16 copy of the field gives one `lha`. Fix: drop the local and read the struct field directly at every use (the extra copy is probably the compiler's global CSE), as in the last block of fn_800FDAE8.
- `fn_8008269C`: Symptom: after a store shared by an if/else, the original issues an unrelated load (e.g. the first word of a by-value struct argument) right away, while the draft puts the argument moves first because prodg_sched.py says the load waits on that store. Fix: write the whole assignment, common multiply included, in both arms instead of using ?:, since the second scheduling pass runs before the arms are merged and the store is then in another block.
- `fn_8000CEC4`: Two rlwinm in a row on one flags word, each clearing one bit, with a single store: write two separate `&= ~bit` statements. One `&=` with both bits cleared should load the mask with lis/ori and use `and` instead, as the three-bit mask in the same function does.
- `fn_8007C23C`: Symptom: a struct-member address is built in the argument register and then copied to a saved one (`addi r4,r28,96; mr r25,r4`), while the draft builds it in the saved register first. Fix: drop the local pointer and write `&e->transform.position` in every call, including those inside later loops, so CSE makes the copy (assigning the local after the first call did not help).
- `fn_80029F08`: Symptom: one extra `mr rX,r0` after `clrlwi r0,r3,31; sth r0,field`, where the value just stored to an s16 field is then used twice as a table index (`T[i]` and `T[i ^ 1]`). Fix: keep the value in an `int` local, store the field from it and index with the local instead of reading the s16 field back.
- `fn_80188E78`: ProDG: when a call result that is stored to a field and kept in a local lands in a new saved register instead of the one the local already had (all saved registers rotate, and `mr r27,r3; stw r27` becomes `stw r3; mr. r30,r3`), write `e->field = obj = call();` instead of `obj = e->field = call();`. When two stores of one value before a call have an argument `li` on the wrong side of the second store, swap the two targets of the chained assignment (`p->a = p->b = v` against `p->b = p->a = v`).
- `fn_800EB188`: Symptom: in a switch, case N tests `arr[i] != NULL` and falls through to case N+1, which repeats the test, but the original's `beq` jumps straight past case N+1's block while the draft's jumps to its start. Fix: test the array expression directly in both cases and assign the pointer local inside the second `if` (`if (p->arr[i] != NULL) { t = p->arr[i]; ... }`); assigning the local before the test stopped the compiler from threading the jump.
- `fn_80076A7C`: Symptom: after a call whose argument depends on a condition, the original has `mr rN,r3; cmpwi rN,0` where the draft (`o = f(c ? a : b)`) gives a single `mr.`, and the argument's `addi` sits on the wrong side of the compare; fix: write the whole assignment in both arms, `if (c) o = f(a); else o = f(b);`, then test `o` after the join. Symptom: an address computed into one register and copied at once to a second (`addi r30,r28,96 ... mr r25,r30`), with the copy used by later calls in loops; fix: write `&e->field` in full at every call instead of keeping it in a local pointer (the copy fits what GCC's gcse pass does).
- `fn_80053980`: Symptom: two if/else arms store to the same float field, but the original keeps both stores (`fmuls f13,f0,f13; stfs f13` in one arm, `stfs f0` in the other) where the draft merges them into one tail with the result in f0. Fix: split the scaled arm into two statements on the field, `e->f = expr; e->f *= 0.5f;` instead of `e->f = expr * 0.5f;`, which puts the product in another register and stops the merge.
- `fn_8019AF30`: Symptom: after a call the original has `mr rN,r3` but still stores and tests r3 (`stwx r3; cmpwi r3,0`), while the draft uses rN for both. Fix: chain the assignment, `p->arr[i] = e = fn(...); if (e != NULL)`, with `e` a function-scope variable that other cases also use; separate statements or a block-scoped `e` gave rN.
- `fn_80034F78`: Symptom: the original loads a float constant before a loop although it is used only once, inside one switch case, while the draft loads it at its use (and the frame is 8 bytes short because one saved FP register is missing); the `.loop` dump says "life 2 ... savings 2 not desirable". Fix: give the constant a longer lifetime with a block-scoped local set at the top of that case, before the calls (`f32 baseY = 15.0f; ... + baseY`), and the loop pass then moves it out.
- `fn_8000C8E4`: Symptom: two adjacent u8 tests (`a->x == 2 && a->y == 6`) compile to separate `lbz` compares or a range check instead of `lwz; clrrwi 16; cmpw`, because a local overlay struct made only of u8 fields has alignment 1. Fix: give the struct a 4-byte-aligned member (for example `u32 pad0[0xFA8 / 4];` as the padding) so the compiler may load the whole word.
- `fn_80077654`: Symptom: inside `switch (i)` in a loop, each case scales a random value by its own case number (mulli 3, shift by 1 or 2), case 0 calls the random function and ignores the result, and a double such as 4.0 sits last in the pool and is loaded with lfd + frsp. Fix: write `(f32)(i * (fn_8019D630() & 3)) + C` and `fn_8019D704() * (f32)i` with the loop counter in every case, because the compiler substitutes i's known value per case and only creates the converted (f32)i constant late.
- `fn_80026F6C`: Symptom: a table read at a fixed entry shows `li rN,12; lhax r0,base,rN; addi base,base,2; lhax r0,base,rN` where the draft gives plain `lha 12(base)` and is 2 instructions short. Fix: declare the table as `s16 t[][2]` and index it through an int local assigned the constant in that block (`area = 3; t[area][0]; t[area][1]`), not with a literal index.
- `fn_80149430`: Symptom: in a run of stores of different constants through one pointer that is not used afterwards, one store (here `sth` of an s16 constant) is issued ahead of a `field |= n` and the float stores, and writing it first in the source gets the registers or the other stores wrong. Fix: make it the LAST statement of the run; the last use of the pointer lowers that store's register weight in the first scheduling pass (-1 against 0 in the prodg_sched.py report), so it is issued first.
- `fn_8006EDB0`: Symptom: a short search loop's found-block sits out of line after the following if/else, and an `mr rX,rIndex` appears just before the loop. Fix: put the search in a static inline helper that ends with `return` (a `break` makes ProDG rotate the loop), and repeat `e->array[index]` in the test, call and store instead of using a local pointer.
- `fn_80196F44`: Symptom: `li rX,0` sits before the first branch, a later `sth rX` stores that zero, and rX is also the register a later call result is copied into (`mr. rX,r3`). Fix: assign the result pointer `s = NULL;` as a statement after the entry `memset` calls (the global's local pointer goes there too), and the field's `= 0` store then reuses that register.
- `fn_80015054`: Symptom: a block repeated with different float factors is factored into a static inline, and the draft gains extra saved FP registers (f29/f30), a bigger frame and factors loaded before the calls. Fix: write the block out in full at each site with one function-scope position and object local, so each literal loads at its use.
- `fn_8005E26C`: A float result that lands in f13 instead of f0 just before its store (`fmuls f13,f0,f13; stfs f13` or `fdivs f13,f0,f13`): split the expression into two statements on the field, `p->x = a * 2.0f; p->x *= 0.5f;`, since the compiler drops the first store but keeps the register choice. An integer sum `(call() & m) + (p->u16field + 5)` that comes out as `addi r3,r3,5; add` instead of `addi r9,r9,5; add r3,r3,r9`: compute the two halves in block-scoped locals or a small static inline helper that returns `random + base`, because function-scope locals give the right shape but the wrong registers.
- `fn_800BAF44`: Symptom: a switch case has its own `li r0,0; stb r0`, but the draft stores the callee-saved register of a local initialised to 0 at the top of the function (`stb r28`), which also swaps that local's register with another's and blocks the tail merge with a sibling case. Fix: the compiler carries the known zero into the case, and about 60 plain C spellings did not stop it, so in that block declare `register u8 next asm("r0")`, set `next = 0` and store `next` (a matching aid).
- `fn_801283A4`: Symptom: a .rodata word holds only a global table's address and is read with `lis; addi; lwz 0(r)` inside a loop of a function that uses r14-r31 plus stack slots; that is the compiler's own pool entry for a hoisted address that got no register, so write plain `T *v = &table[j]` inside the inner loop instead of declaring a pointer constant. Symptom: a sum of two equal constants is left unfolded (`li r9,0x54; addi r27,r9,0x54`) while its sibling rows are folded; write every row as `y + N` with `y = 0x54` assigned once before the loop, which also fixed the order of the hoisted address setup in the preheader.
- `fn_80140758`: Symptom: everything matches except the `addis rX,r9,1` for a far Game block (`&GAME_WORDS->markerDF20`), which sits one or two instructions too late in the entry block, next to a load of another Game field such as `records18`. Fix: swap the order of the two initialised pointer locals so the far-block pointer is declared (and so initialised) first; with initialisers, declaration order does change instruction order (`fn_80140758`).
- `fn_80148EC8`: Symptom: several switch cases end in the same stores and all show wrong tail stores/branch targets, although only one case has the wrong source order. Fix: tails are cross-jumped after scheduling, so correct the store order of the last case in the function first (here the last-case order was the only error) before reordering the other cases.
- `fn_800AE3B4`: Symptom: the frame is 16 bytes too small, one saved register is missing, and a local struct's address (`addi r29,r1,8`) is set at the top of a case although the struct is only filled after later loops. Fix: declare and initialise the struct in its own nested block after those loops, not at the top of the case; this alone took the score from 0.89 to 0.99.
- `fn_801885E8`: Symptom: after a call the original has `mr r31,r3; stw r31,off(rX); cmpwi r31,0`, but the draft gives `stw r3; mr. r31,r3`. Fix: replace the chained `a = e->f = fn(...)` with two statements, `a = fn(...); e->f = a;`.
- `fn_801ADAB4`: Symptom: an s16 sign test in `if (x >= 0 || other)` comes out as `xori r0,x,0x8000; andi. r9,r0,0x8000; bne`, while the draft gives a plain `andi.; beq`. Fix: store the comparison in an s32 local first (`done = p->y >= 0; if (done || other)`).
- `fn_8011E47C`: Symptom: before a loop over table[first + i] the original computes (first*16 + 2) + table while the draft computes first*16 + (table + 2), and the saved registers and frame size are off too; fix: index with the start variable itself and step it with the counter, `for (i = 0; i <= 6; first++, i++)` with table[first] (the order of the two increments decides the order of the addi block at the loop end). Symptom: a small constant such as `li r20,4` is hoisted out of a loop although the original stores it at only one place; fix: write the store block out in each arm of the if/else chain, since the loop pass counts all the copies before they are merged into one.
- `fn_800D430C`: Symptom: after adding a function the link fails with an undefined 12-byte `lbl_` constant (a local `GameVec3 v = {...}` initialiser) that a later function also loads, although that later function has its own copies of the plain float literals. Fix: in the two units seen here, identical struct initialisers appeared once per source file while float literals repeated per function, so a shared struct constant means the functions are one file; write the later function too and merge everything in between.
- `fn_8019916C`: Symptom: at function entry only the `addis` of a Game+0x4C2E0 pointer and the `lis` of a float constant are swapped, a scheduler tie on original position. Fix: reorder the initialised declarations so the float local (`f32 dz = 0.0f;`) comes before the pointer local, but keep both before the struct initialiser (`GameVec3 pos = {...}`), since moving that first changes the registers.
- `fn_800833E0`: Symptom: in a run of stores the order matches, but the register of one `field |= n` is swapped with a constant's `lis` register, and no order of the statements fixes it. Fix: if another OR in the run has a multi-bit mask (`flags |= 0x11`), write it as two statements at different places (`|= 0x10` first, `|= 1` a few stores later); the compiler merges them into one load/ori/store, but register allocation changes, so include both halves in the store-order sweep.
- `fn_80131AAC`: Symptom: one int-to-float conversion of a masked random value (`-((rand() & 1) + 2)`, with fn_8019D630 returning u32) loads its own second double constant and has no `xoris`, while the original shares the signed double with the conversions around it. Fix: write every random pick as `(u8)(fn_8019D630() % n)`, for n = 2 and 4 too; the u8 promotes to int, so the conversion is signed, and the cast leaves no extra instruction because the `andi.`/`clrlwi` mask absorbs it.
- `fn_8011C268`: Symptom: `fabs f1,f1; fmuls f1,f1,fK; fctiwz f0,f1` on a float call result, while the draft puts the product in f0 or adds an `fmr`; or `(flags & 3) == 3 && !(flags & 0x80)` collapses into one `andi. 131` where the original tests twice. Fix: write the product inline with a cast, `byte = (f32)fabs(call()) * 254.0f;`, without a named float for the fabs result or the product, and split the two bit tests into separate `if` statements (`if (...) { if (flags & 0x80) continue; ... }`).
- `fn_8018CD04`: Symptom: an extra `li r3,0` in the entry block whose only visible use is a loop-entry test (`cmplw r3,count`) instead of the loop index's own zero register, and the draft is one register short. Fix: a pointer that later receives a call result is initialised at its declaration (`GameEntity *entity = NULL;`) and is separate from the list-walking variable; CSE then uses the zero register that lives longest.
- `fn_800F16B8`: Symptom: inside switch (i) cases, stored float constants sit at the very end of the constant pool, after constants used later in the function, and the pool's int-to-float double appears early, right after the first case's constants. Fix: write them as expressions of the switch variable, e.g. (f32)(i + 2) * 360.0f * (1.0f / 4096.0f), which the compiler folds late because i is known in each case (377487360.0 is that formula on a small negative u32).
- `fn_80102F20`: Symptom: a u8 flag store shows `andi. r0,r0,MASK; beq; li r0,1; stb r0`, but `(x & MASK) != 0` and `(x & MASK) ? 1 : 0` both collapse to a single `rlwinm`. Fix: write `if (x & MASK) e->f = 1; else e->f = 0;` with the store in both branches, which the compiler merges into one `stb` and reuses the known-zero register.
- `fn_800D6DDC`: Symptom: an extra `mr rA,rB` copies one loop-invariant value into the register of a variable that every switch case in the loop overwrites, and a separate variable for it leaves the draft short with the parameter in the wrong register. Fix: reuse the function's parameter as that per-iteration variable and assign it once before the loop (`value = digit2;`), even though the assignment is redundant.
- `fn_800A0DB0`: Symptom: a loop keeps two registers that both start at 0 and step by 1 (`addi r18,r22,1; addi r20,r23,1 ... mr r23,r20; mr r22,r18`), one used for the table index and one for the loop test, while the draft has one counter and a smaller stmw. Fix: use two variables, `for (index = 0, i = 0; i < 4; index++, i++)`; in the same function an early `addi r28,rObj,OFF` with alternating lfs/stfs copies of three floats means the copy goes through a pointer local (`GameVec3* copy = &object->vectorOFF;`) declared at the top of the block.
- `fn_800416D0`: Symptom: the only difference left is the scratch register of one `andi.`/`andis.` bit test (`andi. r0,r9,2048` in the original, r11 in the draft) inside an `a || b || c` condition. Fix: reload hands out these scratches in rotation and a call in between restarts it, so split the condition into separate `else if` arms that repeat the same call and `goto`; the arms are merged again afterwards and only the register changes.
- `fn_801430EC`: Symptom: two fields of a new object get the same float constant and the draft emits that pair of stfs swapped, or the store that saves the object pointer in its owner comes out after the pair where the original has it before. Fix: reverse the chained assignment (`o->scale80 = o->value78 = k;` instead of `o->value78 = o->scale80 = k;`, since the scheduler emits the pair in the opposite order to the chain's stores), and write the owner's pointer store before that last float assignment.
- `fn_800037D8`: Symptom: two `addi rN,base,off` for addresses used only by calls after a loop already sit before the loop in the original, and the draft matches except that the loop counter's `li` comes out in the wrong place among them. Fix: do not declare pointer locals before the loop; write `&p->a, &p->b` directly in both calls after it, and the compiler moves the address computations up itself with the `li` in the right place.
- `fn_801322F8`: Symptom: two local GameVec3 constants are each copied to two entity fields, and the word stores come out interleaved in the wrong order with the locals' address registers rotated through the whole function (r27/r29 against r29/r30). Fix: write each pair as a chained struct assignment with the higher-offset field inner, and keep a float copy of one of those fields between the two chains (`p->v184 = p->v1B4 = a; p->ref = p->v184.y; p->v190 = p->v1D8 = b;`).
- `fn_800BEDA0`: Symptom: the original has `fadds` with a negative pool constant (-160.0) where the draft written as `x - 160.0f` gives `fsubs` with the positive one. Fix: write `x + -160.0f`, because ProDG keeps the operator and the constant's sign as written.
- `fn_80098EF8`: Symptom: in a clamp block that stores one float to two fields and zero to a u32 and a u8 field, the draft has an extra `li` for the second zero, or the second float store comes out before the `stb`. Fix: write the u32 zero store before the u8 one, and write the clamp expression out in both float stores with the one issued later first (`e->value260 = e->referenceY + 0.0f; e->position.y = e->referenceY + 0.0f;`) instead of copying from the field just stored.
- `fn_800ED9EC`: Symptom: a pointer field is loaded into r3 although no call takes it (`lwz r3,0x81c(r31); lfs f0,0x68(r3)`), while the draft puts it in r9 and orders the following loads differently. Fix: assign it to the same function-scope pointer variable that holds the call results (`obj = fn(...)`) elsewhere in the function, and give a result that must live in a saved register its own variable.
- `fn_80028AD4`: Symptom: identical call tails (`mr r3; li r4; li r5; bl; b END`) in several switch cases stay separate in the original while a shared `x->f++` block is kept at its first copy, but a draft with `if (!f()) { g(); return 0; } x->f++; break;` merges the calls (17 instructions short here). Fix: write each case as `if (f()) x->f++; else g(); return 0;`, because a call that ends its arm right before a join label gets a hidden `(use (const_int 0))` after it in the .sched2 dump, which stops cross-jumping of the `bl`; so an unmerged `bl` before a shared tail means the statement comes after the if/else join, and a merged `bl` means each arm holds its own copy of the statement.
- `fn_800FA4D4`: Symptom: `cmpwi rX,0; mfcr rN` early in the function with no branch after it, then `mtcrf 128,rN; beq` after later calls. Fix: put an empty `if (x != 0) { }` at the early point; the jump is deleted but the compare stays, and the later `if (x != 0 && ...)` reuses its result.
- `fn_800C1288`: Symptom: a pool with a double starts at 4 mod 8, and an earlier linked neighbour still loads a constant just before it through `extern f32 lbl_X[]`. Fix: merge back through the linked neighbours to that function and write the constant as a literal there; if lbl_X is 8-aligned, the whole pool fits without a placeholder.
- `fn_801938AC`: Symptom: a struct copied out of a callee's result has its address built in place (`lwz r9,0xa0(r3); addi r3,r3,0xa0`) where the original uses a separate register (`lwz r11,0xa0(r3); addi r9,r3,0xa0`). Fix: assign the call result to a local pointer first (`node = f(); v = node->positionA0;`) instead of `v = f()->positionA0`.
- `fn_8013FF2C`: Symptom: in a run of flag-word updates on one struct, the original loads word A before word B but stores B before A, and no order of single statements gives both. Fix: write A's update twice, once at its load position and once after B's (`p->a &= ~m; p->b &= ~n; p->a &= ~m;`); the first store is removed as dead, so A keeps its early load and gets a late store (a local holding A's new value across B's update also works).
- `fn_800ABF9C`: Symptom: a switch tree on a byte value (after clrlwi) has an extra cmplwi between the beq and the bgt/blt (`cmpwi 2; beq; cmplwi 2; bgt`), while a `u8` switch variable gives one shared cmpwi and also rotates the saved float constant registers. Fix: keep the narrowed value in an unsigned variable, `u32 pattern = (u8)(call() % 6); switch (pattern)`.
- `fn_80045A84`: Symptom: the only difference is a branch into a shared call block that lands one instruction late, after its `mr r3,rN`, because the block's inline copy fell through from entry with r3 still holding the parameter, so its `mr` was deleted before the copies were merged. Fix: invert the condition and make that call the `else` arm (`if (a || b) {...} else { call }`), so the copy starts at a label and keeps its `mr`.
- `fn_8019837C`: Symptom: two flag words are updated in a row and the original interleaves them as `oris r9; oris r0; ori r9` before both stores, while `a |= 0x200300; b |= 0x400000;` gives `oris r9; ori r9; oris r0`. Fix: split the first mask so that its first statement sets only a low bit and its second still has both halves (`a |= 0x100; a |= 0x200200; b |= 0x400000;`); splitting it as 0x200000 and 0x300, in either order, does not match.
- `fn_800F3640`: Symptom: the original has `lbz r0; cmpwi r0,2; li rN,A; bne; li rN,B` with rN a saved register and a later `bne` reusing the same cr0, while the draft schedules `li rN,A` before the `cmpwi`. Fix: put another `if` on the same condition first, whose body is dead only in flow (here `flags = A; if (c) flags = B; flags = c ? B : A;`); cse still shares the compare, but the dead branch ends the scheduling block after it, and jump2 deletes that branch later.
- `fn_80089DEC`: Symptom: two words loaded from different objects are both masked with clrrwi 16 and then compared with cmpw. Fix: write two adjacent u8 field comparisons between the objects, `a->x != b->x || a->y != b->y`; ProDG folds them into one masked word compare, so no u32 cast is needed.
- `fn_800E73B0`: Symptom: every instruction matches, but two parameters saved at entry have their callee-saved registers swapped (`mr r23,r5` before `mr r24,r4`), and one of them is later overwritten (`if (x > 1.0f) count = 0;`). Fix: copy that parameter to a local at its declaration (`u32 n = count;`) and use and overwrite only the local; the extra copy disappears but the order of the entry moves and the registers change.
- `fn_80009384`: Symptom: a call with a two-way constant argument and computed float arguments has `li r3,A` before the float conversions, the `bne; li r3,B` right before the `bl`, and an extra FP register (`fsub f13; frsp f1,f13`), while a draft with `c ? B : A` inside the call puts the whole test first. Fix: use locals in this order: `id = A; x = ...; y = ...; if (c) id = B; fn(id, x, y, ...);`.
- `fn_801A9D14`: Symptom: in a 4x4-tile index the original has one `clrrwi rX,i,2` shared by `i % 4` and the row term (`mullw rX,rX,size`), while the draft has `srawi` plus extra `slwi`. Fix: write the row term as `i / 4 * (size * 4)`, not `i / 4 * 4 * size` or `i / 4 * size * 4`.
- `fn_8008CB18`: Symptom: the clamp-to-ground block (stores to 0x64, 0x7EC, 0x7E7, 0x260, 0x7E8) comes out in the wrong order or with a second zero register, and linked neighbours such as fn_8008C908 and fn_8008CF78 forced it with memory barriers. Fix: with typed GameEntity fields write value260, transform.position.y, flags7E8, value7EC, (speed7F0,) state7E7 in that order, which gives the original order with one zero register and no barrier.
- `fn_80007034`: Symptom: in a loop, the address of an array element kept in a saved register across a call is `add r30,r28,r3` (index first) in the original, but a local `T *p = &path->points[i];` gives `add r30,r3,r28`, and the sum is stored and then copied (`fadds f1,f1,f30; stfs f1,12(r30); fmr f30,f1`). Fix: drop the pointer local and write one chained assignment through the array, `total = path->points[i].distance = sqrtf(f(&path->points[i - 1].position, &path->points[i].position)) + total;`; two separate statements reload the field instead.
- `fn_8010955C`: Symptom: a float test before a shared tail comes out as `cror; bso tail; b end` in the original, but the draft gives `bns end; b tail` (tail repeated in each branch) or `blt end; b tail` (inverted test with `break`). Fix: write the tail once after the if/else chain and reach it with `if (x >= 0.0f) { goto finish; } break;`, keeping the test in the original's sense.
- `fn_800D7A54`: Symptom: only the entry block differs, with the frame 8 bytes too large, one saved register too few, and a global pointer load placed after the copies of initialised local arrays. Fix: swap the declarations, so the pointer local read through the global (`Sprite *sprite = GAME->x;`) comes before the array whose copy the original issues after that load; the load cannot move above the stores of an array declared earlier.
- `fn_80119B94`: Symptom: `memcpy` with a constant size is a real call with `crclr`, but with `void memcpy();` the `li r5` and `addi r3` before it are swapped, while `void *memcpy();`, `u8 *memcpy();` and `s32 memcpy();` are taken for the builtin and copied inline. Fix: declare `void *memcpy(void *, ...);`, which returns a pointer, keeps the `crclr` and is not treated as the builtin. | Symptom: `add r9,r28,r29` (scaled index first) comes out as `add r9,r29,r28` for a struct copy to `p->array[i]`. Fix: write `*(p->array + i) = ...` instead of indexing.
- `fn_8015D1C0`: Symptom: in a run of three float stores using two constants (one of them stored twice), only the two constants' `lis` instructions are swapped while their `lfs` and `stfs` order already matches. Fix: write the store of the once-used constant first in the source (z, then y, then referenceY); its `lis` then comes first, and the scheduler still issues a store of the reused constant ahead of it.
- `fn_800BE2D0`: Symptom: integer constants hoisted out of a loop, including the 0x4330 word of an int-to-float conversion, sit in swapped saved registers and their li/lis/ori are in a different order before the loop, although the body matches. Fix: permute the field stores inside the loop body, because the hoisted constants follow statement order (in fn_800BE2D0 the converted-float store had to come before the byte store, and the 32-bit constant store last).
- `fn_8011B954`: Symptom: archive pointers relocated as offset + base come out as `add r0,base,off` instead of `add r0,off,base`, and before a call that takes several of them the `lwz`/`add` pairs for the arguments are in the wrong order. Fix: write the relocation as an integer sum with the offset first, `(void *)(entries[i].offset + (u32)archive)`, and compute each argument into its own local before the call in the order of the table's entries, not of the parameters.
- `fn_80155C9C`: Symptom: after calls whose result is stored in a struct field and then used, the original has `mr r11,r3; stw r11,off(rX)` (then `cmpwi r11,0` or the next call), while a draft that reads the field back gives `mr r0,r3` or no copy, and the `lis`/`ori` argument setup of the following calls is also ordered differently. Fix: use one function-scope pointer local for all those results (`entity = f(...); scene->x = entity; if (entity != NULL) entity->y = ...;`), which fixed both at once in fn_80155C9C (0.863 to a match).
- `fn_801118C4`: Symptom: in a loop the original has `mr. r31,r3; ... addi r30,r31,0x114; beq`, but the draft gives `mr r31,r3; ... cmpwi r31,0; beq` with one more instruction. Fix: assign the derived pointer inside the null check (`if (p != NULL) { part = &p->part; ...`), not before it; the scheduler moves the addi above the branch by itself, and a use of p between the call and the test stops the copy and compare from being combined.
- `fn_800DB128`: Symptom: the same pointer field is reloaded at several points across calls and stores, always into one unusual register (`lwz r7,0x28(r30)` and `lwz r3,0x28(r31)` each time), while a draft that writes `a->entity->x` everywhere scatters the loads over r9/r10 and reloads the field for a late compare. Fix: use one function-scope local per pointer and assign it again from the field at each point where the original reloads it (`entityB = b->entity;` four times in fn_800DB128), so all the loads share one variable that conflicts with the scratch registers or takes r3 from the one call it is passed to.
- `fn_80136998`: Symptom: around a `p->f += sin(...) * k` the original keeps the global Game pointer in a saved register and the field in f31 across the call, while the draft reloads the global after the call. Fix: read the global into a block-scoped pointer local just before the preceding update of the same struct, and read the field into an f64 local before the call (`z = work->f; work->f = z + fn(...) * 0.5;`).
- `fn_80097204`: Symptom: a dead `mr r9,rN` from a never-set callee-saved register appears before each late `x % 360` int-to-float conversion, and the function also saves that register. Fix: nothing special, it is the conversion's shared scratch-address copy; plain `(s32)(fn() * 2) % 360 * GAME_PI / 180.0f` repeated in one function gives it without a matching aid.
- `fn_8015607C`: Symptom: in a flag-bitmap test on `&lbl_803381B0->flagsA90`, `bits[n >> 5] & (0x80000000 >> (n & 31))` gives `lwzx r0,r8,r11` (index first) where the original has `lwzx r0,r11,r8` (base first). Fix: spell the word address as a byte offset from the base, `*(u32 *)((u8 *)bits + ((n >> 5) << 2))`, which puts the base register first.
- `fn_80005530`: Symptom: a global float is loaded before a run of zero stores, doubled in the same register (fadds f30,f30,f30) and compared between those stores, while a draft with `x = g->f * 2.0f;` in one statement loads it into another register or moves the whole group. Fix: write `x = g->f;` before the stores and `x *= 2.0f;` plus the clamp after them.
- `fn_800797E8`: Symptom: the original has `fneg f13,f31; fadds f0,f0,f13`, but `x += -step` (or `x -= step`) compiles to a single `fsubs`, because the compiler folds the negation into a subtraction. Fix: put the negation in its own statement with an f32 local, `move = -step; x += move;`, which keeps both instructions.
- `fn_80052DE0`: Symptom: a field is loaded and compared (`lbz; cmpwi`) but no branch uses the result, and a run of constant stores plus a runtime `fadds` of two constants follows. Fix: write an if/else on that field whose two arms hold the same statements, including the derived values (`aim.x = muzzle.x; aim.z = muzzle.z + 100.0f;`) inside each arm and not after the join; the arms merge completely and only the compare is left.
- `fn_800580D8`: Symptom: a pointer field is loaded into r0, tested, then copied with `mr r11,r0` inside the block and used from r11, while the draft loads and uses it in one address register. Fix: test the field itself and assign one function-scope pointer inside each of the two similar blocks, `if (e->p != NULL) { o = e->p; ... }`; a block-scoped pointer, or assigning it before the test, loses the copy.
- `fn_801ADFEC`: Symptom: two callee-saved registers are swapped throughout for a pair of locals (x, y) that are both reassigned later from two struct fields, and changing the declaration or first-assignment order does not help. Fix: swap the order of the two later reassignments (`y = p->b; x = p->a;`), which flips the pair's allocation while the scheduler still emits the original load order.
- `fn_80131FA8`: Symptom: a callee-saved register gets `li rN,0` in the entry block, is stored as a zero byte in a late switch case (`stb rN,0x90`), and also holds a call result in the other cases. Fix: initialise the function-scope result pointer (`Actor *o = NULL;`) and write the late store as a plain `e->state90 = 0;`; without the initialiser the draft is one instruction short and the callee-saved registers shift.
- `fn_8012CCBC`: Symptom: an index that is known to be 0 gives plain constant-offset loads in one switch case, where the original has `li rX,0; add rA,r1,rX; lfsx; mr rB,rA`, and the counters' `li` sit before the block-copy loop of an initialised local array. Fix: declare and zero the counters before the initialised arrays, and assign `index = 0;` again inside that case.
- `fn_80056578`: Symptom: at function entry the scratch registers of `lis player@ha` and `addis rN,game,5` (for the f32 step at 0x52484) are swapped, r11/r9 against r9/r11, with everything else matching. Fix: declare the f32 step local before the player pointer (hit, dt, player); any order with dt ahead of player matched.
- `fn_8008A758`: Symptom: in loops that set or clear bits of a flags field through a variable word index, the original has `addi r3,obj,OFF; mr r7,r3` before the first loop, `mr r7,r3` again before the second, and `lwzx r0,r7,r10` with the base first, while the draft lacks the copies or has the index first (`lwzx r0,r10,r7`). Fix: use `static inline void SetBit(u32 *bits, int n) { u32 *word = bits + (n >> 5); *word |= 0x80000000U >> (n & 31); }`, called inside each loop with `&obj->flags`; passing the address in the call gives the `mr` copies, and the separate word pointer (instead of `bits[n >> 5]`) gives the base-first operand order.
- `fn_800B38EC`: Symptom: a strength-reduced loop over a global array ends in `cmplw rP,rEnd; ble` while the draft gives `cmpw`. Fix: make the loop counter unsigned (`u32 i; i < 4`); the eliminated counter passes its signedness on to the pointer compare.
- `fn_800CCF7C`: Symptom: of two fields computed as a difference and then divided by the same value, the original stores the first field twice (before and after the division) but the second only once, and the FP registers around it differ in the draft. Fix: write both differences to the fields first and then both divisions (`a = x - y; b = z - w; a /= n; b /= n;`), because the second field's earlier store is dropped as dead while the first one's stays; an unrelated integer store in the block (here `timer = 10`) had to sit between the differences and the divisions.
- `fn_8015DB74`: Symptom: the draft is one instruction short because a field is loaded straight into r3 for a call (`lwz r3,216(r31)`), where the original loads it into the saved register of an entry-time local and then does `mr r3,r30`; the entry block's loads and stores are also scheduled differently. Fix: reassign that same local from the field before the unrelated stores that precede the call (`actor = e->actorD8; e->timerA4 = 20.0f; e->state91++; fn(actor, ...)`), not directly before the call; in fn_8015DB74 this fixed both differences (tested with the entry declarations of `record` and `actor` also swapped, which alone changed nothing).
- `fn_801915AC`: Symptom: in `case 0` of a switch, one zero store reuses the switch value's register (`sth r10`) while a neighbouring u8 zero store has its own `li r0,0`, but the draft stores both from the switch register. Fix: write the s16 zero store first, then `state++`, and the u8 zero store last (`e->index9C = 0; e->state92++; e->state93 = 0;`).
- `fn_801A6E94`: Symptom: a 0/1 flag from a bit test is `andi. rX,rY,0x10; mfcr rN; extrwi rN,rN,1,2` in the original (draft gives xori/rlwinm), or `andi.; li rN,0; beq; li rN,1` with the `li rN,0` after the compare (draft puts it before, or folds to one rlwinm). Fix: write both as a full `if (x & bit) f = A; else f = B;` instead of `!(x & bit)`, `?:`, or an initialiser followed by an `if`.
- `fn_801A82D0`: Symptom: a loop's preheader has the right instructions, but the `lis` of a constant used once in the loop comes before the strength-reduced pointer's `addi` instead of after it, because the loop pass (which runs twice) hoisted it in the first run and not the second. Fix: raise the first run's insn count by writing `if (a || b || c) x |= F;` as an else-if chain that repeats `x |= F;` in every arm; the arms are merged into one tail after the loop pass, so the code is otherwise identical.
- `fn_800F947C`: Symptom: a call result is stored to an address-taken u8 and the original later compares it with a plain `cmpwi r9,3`, while the draft adds `clrlwi r0,r9,24` before the compare. Fix: declare the callee as returning u8 instead of s32 in the calling file.
- `fn_80095CFC`: Symptom: a loop over a table of structs (`table[i].y`, `table[i].z`) comes out two instructions too long, with one extra saved integer register (`stmw r24` instead of `r25`) and a frame 8 bytes too small. Fix: use the table's fields in ascending offset order in the source (`.y` at 0 before `.z` at 4), because in this function all three drafts that read the second field first had the extra register and the three that read the first field first did not.
- `fn_8010C3DC`: When several paths share one tail block (here `state = 2`) and the original keeps that shared block before the final `else` part, a nested `if (ok) {...} else state = 2;` puts it after that part. Write the first test as an early exit instead (`if (bad) { state = 2; break; }`), because cross-jumping deletes the earlier copy and jumps into the later one.
- `fn_800DE66C`: Symptom: after a call the original has `fadds f31,f31,f30` on two saved float parameters, which looks like `b += a`, but that draft moves the add above the call and uses only one saved register for the pair. Fix: assign the sum to a new local (`r = b + a;`), which does not live across the call, so the add stays below it and still reuses the dying parameter's register; the parameter in the reused register goes on the left.
- `fn_80053F88`: Symptom: an absolute-value test on a field compiles to `cror so,eq,gt; bns` with the positive path first, where the original has a plain `bge` with the negated path first. Fix: write the ternary as `(x < 0.0f ? -x : x) < C`, not `(x >= 0.0f ? x : -x) < C`.
- `fn_80059024`: Symptom: a neighbour's pool holds a double and ends 4 mod 8, and after its trailing placeholder is removed so the next function can own that constant, every function matches but main.dol comes out larger and most of it differs, probably because the linker pads the 8-aligned .rodata section to 8. Fix: merge forward through the following units until the combined .rodata ends 8-aligned (here three functions, 801FAB98..801FAC50).
- `fn_8006DE00`: Symptom: the link reports an undefined lbl_ for an aggregate initialiser in the middle of the function's own constants, because an unlinked function in the same source file shares it. Fix: define that constant and every aggregate before it as named .rodata constants in address order and initialise the locals by struct copy (wrap an array in a struct so it can be copied); the code stays identical to the braced initialisers.
- `fn_8010A3A8`: Symptom: a two-way constant is stored to two fields just before a call, and with `e->a = e->b = c ? A : B;` the call's `mr r3,r31` comes out between the two `stfs` instead of after them. Fix: write `if (c) { e->a = e->b = A; } else { e->a = e->b = B; }` with the chained store in both arms; the arms still merge to one pair of stores, but both now precede the argument move.
- `fn_80090AE8`: Symptom: in one of two similar `if (e->obj != NULL) { obj->y = A; obj->z = B; }` blocks the original has `lwz r0; cmpwi r0,0; beq; mr r3,r0`, and both blocks store the first constant from f13 and the second from f0, while the draft tests and stores through r10 with f0/f13 swapped. Fix: test the field itself, then assign it inside the if to one function-scope pointer shared by both blocks (`if (e->obj != NULL) { p = e->obj; p->y = A; p->z = B; }`); block-scoped pointers or assigning before the test do not match.
- `fn_800FA948`: Symptom: a switch index narrowed from a call result goes to r0 in the original (`subf r3; clrlwi r0,r3,24; cmpwi r0,1`), while the draft keeps it in r3 (`clrlwi r3,r3,24`). Fix: use one function-scope variable for the index and for a later value that is computed while r3 holds another call's result (here `value = (u8)(call() % 3)` and later `value = count % 10`), so the shared variable conflicts with r3 and gets r0.
- `fn_800A6CB8`: Symptom: in `case 0:` of a switch on a u8 field, the original stores zero to both an s16 and a u8 field from the switch value's own register (`sth r30; stb r30`), while the draft adds a separate `li r9,0` for the u8 store and is one instruction long. Fix: write the u8 store before the s16 store (`e->state830 = 0; e->countA2 = 0;`), the reverse of the existing 's16 store first' entry, which covers a fresh zero register.
- `fn_8005B2CC`: Symptom: in a run of stores on a new object, the `ori` of a `flags |= n` and an `sth` of a loop-derived value (`i * 30`) come out swapped. Fix: permute the three statements; every order with the s16 store before the f32 constant store, or with the `|=` last after the f32 and s16 stores, matched.
- `fn_800519CC`: Two adjacent u8 tests (kind90 == 1 && state91 == 0) stay as two lbz compares instead of folding into lwz; clrrwi 16; cmpw when the struct they are read through has only u8 members, probably because its alignment is 1. Read them through a struct with a 4-byte member (GameEntity) and the fold appears.
- `fn_801218F8`: Symptom: several pointers are loaded from one struct at entry in the right order, but one sits in the wrong volatile register (r8 where the original has r11), and a later block's `lis` constants and stores are misordered as a result. Fix: permute the source order of those entry assignments (here `split = self->split;` had to come before `sample = self->sample;`), because the emitted load order stays the same while the register choice changes, and that also corrects the second scheduling pass.
- `fn_801347CC`: Symptom: after a null-checked call, a run of stores has a field copied from the result (`lhz r11,0x98(r3)` ... `sth r11,0x9e(r30)`) whose store comes last in the original, while the draft loads it late into r0 after another store. Fix: write the copied-field store as the first statement of the run, before the constant store and the `state++`.
- `fn_80123CA8`: Symptom: after `if (p->active == 0)` the draft keeps the tested field in a callee-saved register and stores it as the zero for later `= 0` stores, where the original tests it in r0 and loads its own `li r0,0` and `li r30,0`; a `c ? 1 : 2` stored to a field sits in between. Fix: write that `?:` as `if (c) p->f = 1; else p->f = 2;` with the store in both arms, which stops the known zero from being carried past it and gives `li r0,2; beq; li r0,1; stb`.
- `fn_800FFF8C`: Symptom: the function matches, but the link fails with `undefined: lbl_X` for a 4-byte 0.0f that sits between two units' .rodata ranges and is loaded by a linked neighbour as an extern (dtk apparently takes the lone zero word for alignment padding). Fix: write the neighbour's constant as a literal 0.0f so its unit owns that word, for example by merging the two units with `VJ add SLOT FN FILE.c NEIGHBOUR`.
- `fn_8013BD7C`: Symptom: a vector's three fields each become (field - other) / constant, and every instruction matches except that the last quotient reuses f0 (fdivs f0,f0,f8) where the original has a new register (fdivs f11,f0,f8). Fix: write all three subtractions on the fields first (v.x -= a.x; v.y -= a.y; v.z -= a.z;) and then the three divisions (v.x /= 100.0f; ...); one expression per field, or subtract and divide alternating per field, both gave the wrong register.
- `fn_8006FA2C`: Symptom: two fields get the same float constant next to a `flags |= n` on the same object, and the original has the `oris` between the two `stfs` while a chained `g->a = g->b = k;` draft puts both `stfs` first. Fix: write two separate assignments (`g->a = k; g->b = k;`) instead of the chain; the `|=` statement can then stand before or after them.
- `fn_800BDF2C`: Symptom: an empty counting loop whose bound is loaded into r0 for the entry test and then copied after the branch (`lha r0; cmpw; bge; mr r11,r0`), where a plain empty `for` loads it once into one register. Fix: the source loop had a body whose result is never read, e.g. `if (parts[n + i] != NULL) count++;`; the dead counter stops gcse from hoisting the bound, and the exact dead test decides the copy's register (r9, r10 or r11).
- `fn_800DECF8`: Symptom: everything matches except that the return-value variable and another caller-saved variable swap registers (the original has the result in r3 and the other value in r8, the draft the reverse plus an extra mr r3,rX), because both prefer r3 and the .lreg use counts and live lengths favour the other one. Fix: wrap the result's assignments, together with the statement before them, in do { ... } while (0), since uses inside a loop count more in the allocation priority; with the preceding struct copy left outside the loop, or with result = 0 written ahead of the if instead of in an else, a cmpwi/li pair came out swapped.
- `fn_800AB000`: Symptom: a product is compared with 0, one arm does `fsubs f13,f12,f0`, the other `fadds f13,f12,f0`, with the field loaded once before the compare and one shared store, while a draft with `f = v < 0 ? f - v : f + v` reloads the field in each arm. Fix: write `e->f += ABS(v)` with the ABS macro; the compiler pushes the addition into both arms and turns `+ -v` into a subtraction.
- `fn_8005B5F8`: Symptom: every instruction matches but f12 and f13 are swapped throughout several separate compare blocks, each testing a different field (heightA94, heightA50, valueAD8). Fix: load all of those fields into one function-scope f32 local; in one block (valueAD8) a constant already holds f13, which forces the shared local into f12 everywhere, and sharing it among only some of the blocks changes nothing.
- `fn_80125390`: Symptom: a loop reading two arrays 16 bytes apart in a struct compiles to two base registers with lhzx (and extra saved registers), while the original walks one pointer with lhz 0(r) and lhz 16(r). Fix: declare the field as one array and index it as coef[i] and coef[i + 8], because separate member arrays or an extra constant array dimension keep two bases, and an explicit p++ pointer allocates differently.
- `fn_800D079C`: Symptom: in a clamp such as `if (e->x < s->f + 0.0f)`, the draft reloads the field and repeats the `fadds` inside the block (4 instructions too long), while the original stores the sum it already compared. Fix: write the float store before the `e->state++` on a u8 field, because the u8 store may alias the float field and discards the computed value.
- `fn_801AD708`: Symptom: a newly-set-bit test (`current & ~previous & bit`) has the right instructions (`andc; and.`), but the previous word must be loaded first, the registers are rotated and a `li r6,0` before the preceding call is out of place. Fix: write it as `(current ^ previous) & current & bit`, which compiles to the same andc. Symptom: in a loop preheader the `li` of small constants passed to inline GX vertex calls must come before the `ori` of a division constant. Fix: assign the constants to s16 locals (`u0 = 0; u1 = 0x100;`) in the loop body just before the divisions.
- `fn_801AD170`: Symptom: only the operand order of an indexed store through a pointer local is wrong (`stbx r11,r29,r30` where the original has `stbx r11,r30,r29`, offset first), and `p[i]` or a pointer to the element does not flip it. Fix: add the address as integers with the offset on the left, `*(s8 *)(offset + (s32)p) = v;`, because integer addition keeps the written order while pointer addition always puts the pointer first.
- `fn_8000FEE0`: Symptom: a call argument is computed as `fmuls f2,f31,K; fadds f2,f2,f2`, and the pool holds K but no 2.0. Fix: write `x * K * 2.0f` with the pool's K; the compiler turns the multiplication by 2.0f into an addition and emits no constant for it.
- `fn_800663AC`: Symptom: a float range test that branches to a shared out-of-range block is plain `ble out; blt past` in the original, but a draft with `if (x <= lo || x >= hi)` gives `cror so,eq,lt; bso` and `cror so,eq,gt; bns`. Fix: write it as the negated in-range test, `if (!(x > lo && x < hi))`.
- `fn_800BD1F8`: Symptom: the draft saves one extra FP register (frame 8 bytes larger) and has `lfs f31,x` before a call plus `fmr f1,f31` after it, where the original loads the field straight into f1 after the call. Fix: the inner call was nested as a later argument, `f(v.y, g(...) + K, ...)`; assign `angle = g(...) + K;` to a local first, then call `f(v.y, angle, ...)`.
- `fn_8006F3B0`: Symptom: in a search loop the draft has `cmpw cr0; cmpwi cr7; beq cr0; ble cr7` while the original has cr7 and cr0 swapped (`cmpw cr7; cmpwi cr0`); fix: write the loop directly in the function with `break` instead of in a static inline helper with `return`, so the exit test's condition pseudo is numbered before the body's compare. Symptom: `li rSaved,1` before the loops and `clrlwi r4,rSaved,24` at the call instead of `li r4,1`; fix: keep the constant in an s32 local set before the loop and pass `(u8)local` (a u8 local is folded to the constant), and if the `li` order is off, move the assignment, e.g. into the for-initialiser after `i = 0`.
- `fn_80154008`: Symptom: in a loop testing and setting bits of a bitmap inside a struct, the original has `add r31,idx,obj; lwz/stw OFF(r31)` for each word, but `p->bits[i >> 5]` gives a hoisted `addi rN,obj,OFF` with `lwzx`/`stwx` and one extra saved register. Fix: write the word as `*(p->bits + (i >> 5))`; an inline helper returning that pointer or a union word array gave `lwzx` again.
- `fn_80101988`: Symptom: a single read of a global struct field comes out as `lis; addi rX,sym@l; lwz off(rX)` where the draft folds it to `lis; lwz sym+off@l`, while later reads of the same field use what looks like a separate symbol (lbl_8026E954 is lbl_8026E940+0x14, the held word; lbl_8026E958 is +0x18, the pressed word). Fix: treat the separate symbols as fields of the one struct and write every access as `lbl_8026E940.held` or `.pressed`; in fn_80101988 one later held read spelled as lbl_8026E954 was enough to lose the `addi`.
- `fn_801A723C`: Symptom: two single-bit tests passed as 0/1 call arguments come out as `andi.; mcrf cr7,cr0; andi.; mfcr; extrwi; extrwi`, while `(flags & 1) == 0` or `? 0 : 1` in the argument gives `xori` and `rlwinm`. Fix: use a u8 local per argument, `a = 1; if (flags & 2) a = 0;`, and write the test that comes second in the original first in the source, because the scheduler reverses the two.
- `fn_8007A5B0`: Symptom: a compare whose result nothing uses, or a conditional branch that only skips such a compare (`beq cr7,L; cmpwi r28,1; L:`), sits right before a single store. Fix: write the full `if (m == 2) x = v; else if (m == 1) x = v; else x = v;` with the same statement in every arm; the arms are merged into one after dead-code removal, so the compares stay.
- `fn_8018A344`: Symptom: several words of one struct each get two masks (rlwinm 0,27,24 then rlwinm 0,23,21 for ~0x260); the second masks come out in load order, but the word masked last is stored first. Fix: write a pass of `p->f &= ~0x60;` over all the words, then `local = p->f & ~0x200;` for the others, `p->last &= ~0x200;`, and then store the locals; a single `&= ~0x260` gives `li -609; and` instead.
- `fn_80128FBC`: Symptom: the original indexes a pointer table through `li rN,sym@sda21; lwzx`, but a draft that declares the table with the size in symbols.txt (0x18) gets `lis`/`addi` and rotated registers. Fix: the symbols.txt entry covers several objects, so declare only the real table, 8 bytes or less (`extern char *lbl_80337860[2];`), after checking in the DOL where its valid pointers end.
- `fn_800A0780`: Symptom: in repeated flag-bitmap tests every lwzx/stwx has the index register first (`lwzx r11,r9,r10`) where the original has the base first, although `&g->flagsA90` sits in one register throughout. Fix: drop the local `u32 *flags = g->flagsA90;` and index the array member of the global's struct in each test (`g->flagsA90[n >> 5]`, member declared `u32 flagsA90[8]`); the compiler still computes the base once, so the byte-offset cast listed under fn_8015607C is not needed.
- `fn_8000A99C`: Symptom: a switch tree is missing compares against a middle value while the original still has the extra range test (cmplwi/bgt pairs) and nothing in the code tests that value separately. Fix: a case that shares the default body still counts as a tree node, so write it explicitly (`case 0x100: default:`); leaving it out made the draft 5 instructions short with a differently balanced tree.
- `fn_8004401C`: Symptom: a run of zero stores to u32, u8 and s16 fields uses one zero register in the original, but the draft emits a second `li rX,0` (one instruction too many) and, once that is fixed, the integer stores still sit in the wrong place among the float ones. Fix: write the u32 store first, then the u8 stores, and the s16 store last (the s16-first rule only covers runs without a u32), then sweep only the positions of the float stores and the `flags &= ~n` statement; here u32, float, u8, u8, float, flags, s16 matched.
- `fn_8018EDEC`: Symptom: two saved parameters have their callee-saved registers swapped, one of them is conditionally overwritten, and copying it to a local at its declaration changes nothing. Fix: assign the copy as a separate statement after the first call (e.g. `type = kind;` just before the tests) and use only the local from there on.
- `fn_8012C604`: Symptom: two adjacent fields get the same float constant and the draft swaps one of the stfs with an argument li before the following call (li r4 on the wrong side), everything else matching. Fix: swap which of the two fields is stored first in the source (or reverse the chained assignment); in fn_8012C604 the field whose store comes out second had to be written first.
- `fn_80130368`: Symptom: in a run of float-constant stores ending in a chained `a = b = K;` plus a `flags |= n`, the `lis`/`lfs` order of the constants and the place of the flags `stw` are wrong, although every instruction is present. Fix: write the `|=` between the single-use constant's store and the chained store (`x = 210.0f; flags |= n; a = b = 0.8f;`), not before or after the whole run; in fn_80130368 this fixed two blocks at once.
- `fn_8009D4CC`: Symptom: a byte field is tested as `cmpwi 3; bgt; cmpwi 2; blt` before a guarded early return, while `x >= 2 && x <= 3` folds to `addi -2; cmplwi 1; bgt`. Fix: write it as a switch with stacked labels, `case 2: case 3: if (...) { ...; return; } break;`.
- `fn_80091590`: Symptom: the same placement code appears in two separate blocks, but each copy uses its own stack matrix (r1+0x38 in the first, r1+0x8 in the second), while a draft with a block-scoped matrix in each gives both the same slot and cross-jumps the shared code, leaving the frame too small. Fix: declare the matrix at the lower stack offset at function scope and the other one inside its block; both then get their own slot and the two copies stay separate.
- `fn_800C3370`: Symptom: a pointer field is null-tested in r0 and then copied (`lwz r0; cmpwi r0,0; beq; mr r9,r0`) before its fields are read, or a join block starts with `mr r5,r3` ahead of an unrelated load, while the draft loads straight into r9 or issues the load first. Fix: test the field itself, then assign it inside the block to a pointer variable of the enclosing scope that is assigned again after the block (a block-local pointer is folded away); for the join, assign the result in both arms of an if/else instead of copying it once after the join, since the two copies are merged only after scheduling.
- `fn_8018BAA4`: Symptom: a nested switch has inner arms with identical calls (`li r7,0; bl; b END`) that stay separate in the original, while a draft that breaks out of both switches and does `x->f = 0;` once at the end merges them. Fix: write the final store in every outer case (`x->f = 0; break;` after the inner switch, and again in `default:`), because the inner switch's join label then survives and keeps the calls apart, while the stores themselves still cross-jump into one `sth`.
- `fn_800B3670`: Symptom: a 0/1 choice from a float compare that is stored to a struct field comes out branch-free in the draft (`fcmpu cr7; mfcr r0; rlwinm`) where the original has `fcmpu cr0; blt; li r0,0; b` and a shared `li r0,1`. Fix: replace `e->f = x < K ? 1 : 0;` with `if (x < K) e->f = 1; else e->f = 0;`; the opposite form `x < K ? 0 : 1` already gave a branch and matched either way.
- `fn_80104D78`: Symptom: in a field set to a sum of two products (x*A + n*B*x), only the FP registers around the final fmadds are swapped or its two fmuls are in the wrong order, and neither operand order of the single expression fixes it. Fix: split it into two statements, `e->f = x * A; e->f += n * B * x;`, and the compiler drops the first store and computes the first product into its own register.
- `fn_800A2464`: Symptom: a function matches alone, but once an earlier function with float constants is merged in front of it, two independent instructions swap (here `lis r23` and `frsp`), and dummy-function tests showed that only the number of earlier constants matters, failing when it was 1 or 11 (probably the compiler's .LC label numbers gaining a digit inside this function's pool). Fix: do not reorder the C; merge the remaining contiguous neighbours that own the preceding constants, or sweep the count with a dummy function that stores N float literals to see which counts fit.
- `fn_8011E9C8`: Symptom: in a counted loop `for (s32 i = 0; i < N; i++)` whose body tests `i == N-1`, the draft hoists `cmpwi cr7,i,N-1` to the preheader and the latch, while the original compares in cr0 at each use. Fix: declare the counter `u32`: the exit test `i < N` becomes `i <= N-1`, and with a signed counter that is the same compare as the body's, so the two are shared; unsigned makes it a different compare (the .jump dump shows the exit compare).
- `fn_80085334`: Symptom: two adjacent `+=` statements both use an int-to-float conversion, the float registers are permuted, and the pool's 0x43300000 double comes before the float constants of the statement whose store is emitted first. Fix: constant-pool order shows source order even when the scheduler swaps the stores, so write the statement that needs only the conversion first (`pos.z += v * n;` before `rot.x += 2.0f * v * PI / 180.0f * n;`).
- `fn_800A3BF0`: Symptom: two similar bubble-sort loops keep list[j] and list[j+1] in the same registers in both, and the shifted offset has a lower-numbered free register (r9) in only one of them, while a draft with `list[j]->f > list[j + 1]->f` and a block-scoped swap matches one loop and rotates the registers in the other. Fix: use two function-scope pointers shared by both loops (`a = list[j]; b = list[j + 1]; if (a->f > b->f) { list[j] = b; list[j + 1] = a; }`), so each is one pseudo that has to avoid the registers busy in either loop.
- `fn_800A407C`: Symptom: an absolute value compared with a constant has the constant's `lis` duplicated in both arms (`bge L; lis; fneg; b M; L: lis; M: lfs; fcmpu`), while `if (x < 0.0f) x = -x; if (x > K)` gives one `lis` and no `b`. Fix: put the conditional inside the comparison, `if ((x < 0.0f ? -x : x) > K)`, as an ABS macro would.
- `fn_800F93F8`: Symptom: a small loop reloads its constants on every pass (`li r0,0` or `addi rX,rY,off` inside the loop) while a do/while or while draft moves them in front of it. Fix: write the loop as a label with `if (cond) goto again;`, because the compiler then does not treat it as a loop and hoists nothing.
- `fn_800F4D74`: Symptom: `entity->flags |= n` and `entity->f += game->value52484 * K` are interleaved in the original (flags loaded before the two float operands, stored after the fmadds), but the draft finishes one statement before the other and swaps the FP registers. Fix: read the global's field into a local declared before both (`f32 dt = game->value52484; e->flags |= n; e->f += dt * K;`); neither order of the two plain statements gave it.
- `fn_800DFFE0`: Symptom: before a list-walk loop the original has `mr r31,r26; cmpwi r26,0` (list head copied, head compared), but the draft merges them into `mr. r31,r26`, although a later loop's pointer also sits in r31. Fix: give the later loop its own pointer variable instead of reusing the walk variable; both still get r31, and the copy and compare stay separate.
- `fn_800E0830`: Symptom: after an if/else whose arms compute a float-to-s16 value, the original repeats the int-to-float setup (`lis 0x4330`, the `lis`/`lfd` of the magic double), but a draft with `f32 scale = (s16)(...)` in the arms is two instructions short. Fix: make the variable itself an `s16` assigned in both arms and let each later use convert it, which puts the second conversion after the join.
- `fn_800E0E2C`: Symptom: in a call-free run of constant stores, the first small-data global stores have the right instructions, but their constants and the work-area pointer are in the wrong registers (draft `li r0,0; stb r0` with the pointer in r9, original `li r9,0; stb r9` with the pointer in r11). Fix: declare those globals `volatile`, and check whether a linked neighbour already does.
- `fn_800A270C`: Symptom: the draft has one extra `mr r4,r3` after a call and the following arithmetic runs in r4 where the original stays in r3, because the result was assigned back to the second parameter (`amount = f(amount * k / 100)`). Fix: put the call result in a new local (`value = f(...)`) and use that from there on.
- `fn_800E7BE8`: Symptom: a u32 field gets `clrlwi rX,rX,2` (mask 0x3FFFFFFF) before a round-up, and `x * 4 / 4` is folded away to plain x. Fix: write `(x * 4) >> 2`, which keeps the mask.
- `fn_800E80D8`: Symptom: in `array[i % 3]` the remainder, `mulli` and `addi` should all stay in r9, but the draft splits them between r9 and r0 because a function-scope index variable is set in both branches. Fix: drop the variable and write the index inline in each branch, `&p->items[(u16)(p->frame % 3)]`.
- `fn_800E8AF4`: Symptom: a loop re-reads struct fields on every pass in the original, but the draft merges two flag tests into `clrlwi 30; cmpwi 1` and keeps the fields in registers across the loop. Fix: write the tests as two separate `if (...) break;` statements instead of one `||` condition.
- `fn_800C7D60`: Symptom: a float in symbols.txt has size:0x8 align:4 (4 bytes of padding after it) and the next constant is only a float, so it is unclear which neighbours share a source file. Fix: that padding is the 8-aligned start of a new file's .rodata, so put the unit boundary there and merge the functions between two such gaps (0x80200A4C and 0x80200A6C separate fn_800C7C40.c, fn_800C7FA8.c and fn_800C821C.c).
- `fn_800CF3E4`: Symptom: position fields are stored, then the inputs in an embedded sub-struct (base register = object + 0x114) are reloaded after every store, while the draft using `e->work.x` loads them once and combines the arithmetic into fmadds with too few instructions. Fix: read the sub-struct through a local pointer, `Work *work = &e->work;`, so the compiler can't tell the two bases apart and reloads as the original does.
- `fn_800D2D94`: Symptom: a field is compared with 0 into cr7 near the top (cmpwi cr7,r0,0), but the only branch on cr7 comes much later, at a second test of the same field. Fix: write a redundant early test that assigns the value the variable already holds (last = 0x14D; if (kind == 0) last = 0x14D; if (kind == 1) ...); the assignment is deleted and the later kind == 0 test reuses its compare.
- `fn_8009FCA0`: Symptom: a constant-count loop ends in `cmpwi N; blt`, and a field read in both this loop and an earlier one is loaded afresh in each, while the draft loads it once before the first loop and copies it (`mr`, `clrlwi`, one more saved register). Fix: make the bound a local initialised at its declaration at the top of the function (`s16 tableCount = 2;`); assigning it just before the loop fixes the compare but not the shared load.
- `fn_800A0A24`: Symptom: a float constant stored in one switch case or branch sits last in the constant pool, after constants used later in the function, and the same field was already given a constant before the switch. Fix: write a compound assignment on the field (`x = 1.6f; ... case 1: x *= 1.25f;`), because cse folds it to a new constant (2.0f) only after all the literals are in the pool.
- `fn_800D9354`: Symptom: tests of two adjacent byte fields stay as two lbz/cmpwi pairs in the original, but the draft's `a->x == 6 && a->y == 4 && ...` folds them into lwz; clrrwi 16; cmpw in a struct that also has u32 fields. Fix: nest the ifs, `if (a->x == 6) { if (a->y == 4 && ...) return 1; }`, because the compiler only folds tests joined by && or || in one expression.
- `fn_800C7548`: Symptom: the draft is one instruction short because the final float-constant store of an if arm cross-jumps with the else arm's, while the original loads that constant into f12 (f0 and f13 skipped) and keeps its own store. Fix: write the overwritten statement a sibling function has at that point, `p->f *= p->g; p->f = 0.0f;`; the product is deleted but its two operands still occupy f0 and f13 when the constant's register is chosen, so the stores differ and don't merge.
- `fn_800C7A60`: Symptom: a two-way small constant stored to a u16 field (`li r0,2; beq; li r0,4; sth r0`) comes out in r11 and the next statement's float loads and fadds operands are swapped when written `p->h = c ? 4 : 2;`. Fix: write `if (c) p->h = 4; else p->h = 2;`, which gives the same single store but the original registers and load order after it.
- `fn_8008C204`: Symptom: both arms of an if set r4 to the same stack address from different registers (mr r4,r9 / mr r4,r29) and join just before the call's other argument loads. Fix: write the call once after the if/else with a plain &local, not duplicated in each arm; the compiler itself moves the address computation into both arms.
- `fn_801511D0`: Symptom: the original has one unsigned range check (addi -lo; clrlwi 24; cmplwi; bgt) after another condition, but the draft `a && x >= lo && x <= hi` gives two separate compares. Fix: group the two bounds, `a && (x >= lo && x <= hi)`, because ProDG only folds the pair when the bounds are the two operands of the same &&.
- `fn_801472A8`: Symptom: one extra `mr r11,r3` after a call whose pointer result is used once more (`*p &= ~2`) just before the next call, where the original keeps it in r3. Fix: declare the pointee as a small struct and write `p->flags0 &= ~2`; a store through a plain `u32 *` makes the following load of the GAME pointer wait, so `li r3,...` is scheduled ahead of the last use of r3 (the alias rule itself is already in TECHNIQUES.md, this symptom is not).
- `fn_8019CC28`: Symptom: a search loop `for (i = 0; i < count; i++)` starts with `cmpwi count,0; ble` in the original where the draft has `li i,0; cmpw i,count; bge`, while the later tests stay `cmpw i,count`. Fix: initialise the result pointer in its declaration (`Slot *slot = 0;`), which made fn_8019CC28 match; on a quick draft of fn_8019CB30 (not in this task, not landed) the same change also gave the original's first test, leaving only its different stores after memset.
- `fn_8010BD10`: A constant 1 is held in a callee-saved register across calls and stored to a state byte, where the draft reloads the byte and adds 1. Write `state = 1;` instead of `state++;`, placed before the flags update.
- `fn_8010C870`: The last-use store of a constant is issued just before the store of another single-use constant (stfs 0.0 before stb 0x80), but the original has them the other way round. Move the single-use constant's statement up among the last few stores, before the final float store, so its li is ready one cycle earlier.
- `fn_800090C0`: Symptom: a switch tree reaches a case body by a bare `bgt`/`blt` with no `cmpwi` for that value, or has a `bgt` to the default where the draft has none. Fix: the values on both sides of the untested one are cases too, so add empty cases for the missing neighbours (for library result codes, start from the library's full list of codes).
- `fn_80124870`: Symptom: two if/else-if arms end in the same call with different arguments and the original shares the single `bl` (`lha r4; b` to the other arm's `bl`), while the draft keeps two `bl`s and is one instruction too long. Fix: end the first arm with its own `return 0;` and make the second a separate `if`, not `else if`, so both tails are `bl; li r3,0`, probably because one matching instruction alone is not merged.
- `fn_800B0E1C`: Symptom: a clamp to a minimum that is also a later call argument (`fmr f12,f0; lfs f1; fcmpu f0,f1; bge; fmr f12,f1`) comes out with the compare on the copy (`if` form) or, with `?:`, with the value in f1 and an extra `fmr f1,f12`, because the value inherits f1 from the call result it was divided from. Fix: write the clamp as `c = v < K ? K : v;` and break the f1 tie by computing the quotient into the variable that held the divisor (`r = p / 1.5f; r = d / r; v = r * r;`), so the quotient and v land in f0.
- `fn_80126CEC`: Symptom: when a u16 local is updated with an OR in both arms, the original has `or r31,r0,r31` in one arm and `or r0,r31,r0; clrlwi r31,r0,16` in the other, but a draft with `value |= (part & 0xF) << 12;` and `value |= part & 0xFFF;` is two instructions short because the arms share one `or`. Fix: write the shifted arm as `value = (part << 12) | value;` (new part on the left, no mask) and the other as `value = value | (part & 0xFFF);`; the operand order then differs, the arms no longer merge and the truncation stays.
- `fn_80121D4C`: Symptom: a loop over a global struct array ends in `cmpw rP,rEnd; ble` (or walks one pointer with `bdnz`) in the original, while a draft that writes `table[i].x` everywhere keeps a separate counter (`addic. rN,rN,-1; bne`) or uses indexed loads (`lhzx`, `lwzx`). Fix: assign the element pointer as the first statement of the loop body, before the `if` (`p = &table[i]; if (p->x != 0) f(p);`); assigning it inside the `if` does not work.
- `fn_80124C60`: Symptom: a table search in which two pointers step by the element size, `cmpw rP,rEnd; bgt` sits in the middle of the loop, and the first iteration is peeled (or entered with `b` past the increments), while a pointer-walking draft keeps `li r8,0` and an extra entry compare. Fix: write a signed index loop, `for (i = 0; i < 4; i++) { s = &tbl[i]; if (s->x == key) break; }`, with `s` declared outside the loop and initialised to NULL; the counter is then eliminated in favour of the pointer.
- `fn_80125978`: Symptom: in two similar blocks that each store 0 through a pointer field (`*s->p[0] = 0;` and `*s->p[1] = 0;`), the original loads the pointer into r11 in both, while the draft uses r9 in the second block and r0 for the first block's zero. Fix: load both pointers through one function-scope local (`q = s->p[0]; q->state = 0;` and later `q = s->p[1]; q->state = 0;`).
- `fn_80125A48`: Symptom: a table lookup keeps two copies of the element pointer (`mr r3,r9`, both stepped each iteration) and returns with `beqlr`, while a draft that returns `&tbl[i]` recomputes the address after the loop. Fix: declare `T *p = &tbl[i];` inside the loop body, use it for the field tests and return `p`.
- `fn_800D88E4`: Symptom: `lwz r0,F(r9)` comes before the `andi.; beq` that guards only `ori; stw` to the same field, and with an if/else draft two long-lived registers are swapped although the instruction count is right. Fix: write `value = p->f; p->f = (src & from) ? value | to : value;` (here a static inline taking `&p->f`), because GCC expands `c ? A|B : A` as an unconditional store of A, removed later as a no-op, plus a conditional store, and those extra insns lengthen live ranges in global allocation; reading `p->f` directly in both arms doesn't do it.
- `fn_8011F584`: Symptom: for `id = value % 10 + K` the original computes quotient, remainder and sum all in the callee-saved register of `id` (`srwi r30,r9,3; mulli r0,r30,10; subf r30,r0,r29; addi r30,r30,127`), while the draft keeps the quotient and remainder in r9. Fix: split it into `id = value % 10; id += K;`.
- `fn_800D53EC`: Symptom: in the first of several similar blocks a narrowed value is extended into another register (`extsh r9,r11` where the original has `extsh r11,r11`), while the later blocks match. Fix: the blocks share one s16 local; give each block its own local (hundreds, tens, ones).
- `fn_8013A2D4`: Symptom: in a loop with two `(u8)(fn_8019D630() % N) + K` values converted to float, the draft hoists the second division constant (lis/ori 0x88888889) out of the loop, using one more saved register and a frame 8 bytes too small, while the original rebuilds it at its use. Fix: assign each result to an s16 local before the float use (`value = (u8)(rand() % 15) + 3; p->f = value;`); both sites are needed, probably because each sign-extend raises the loop pass's insn count and is combined away later (compare `real insns` in the .loop dump).
- `fn_80057294`: Symptom: in a long || chain that compares one float field several times, the original copies the field after its first load (`lfs f13; fmr f11,f13`) and uses the copy in the later compares, while the draft reuses f13 and is one instruction short. Fix: move the last test out of the || chain into its own `else if` with the same body repeated (`if (a || b || c) f(); else if (y >= limit) f(); else ...`); the calls still merge into one and the fmr appears.
- `fn_8006D00C`: Symptom: the float argument's load lands on the wrong side of an integer argument's load or of a call that computes that integer argument (the draft lacks the saved f31). Fix: swap the float and integer parameters in the callee's prototype; they use separate registers, so the ABI is unchanged but the evaluation order follows the prototype.
- `fn_800CB690`: Symptom: after `if (f(x) == 2 && ...)` the original stores the still-live call result (r3) as the new state first in the block, and with `state = 2` as the first statement a `field *= k` store is issued ahead of it. Fix: write `state = 2` as the last statement, and use the constant-pool order to fix the order of the float statements before permuting the rest.
- `fn_800CDBE8`: Symptom: one flag word gets a bit set and another cleared with a single load and store, the load comes first in the block but the store comes after other fields' stores. Fix: put `flags |= a;` first and `flags &= ~b;` after those other stores; written next to each other, the two statements give the wrong store order or swapped registers.
- `fn_800E348C`: Symptom: the address of an element in a table that follows a header word is `addi r11,r10,4; add r11,r11,r0` in the original, but `&table->entries[i]` or `(T *)(table + 1) + i` folds the 4 into the index and rotates the registers after it. Fix: compute it in two statements on one variable, `entry = (T *)(table + 1); entry += index;`, then permute the order of the following field statements.
- `fn_801517DC`: Symptom: in `p->flags |= n; p->x += a * GAME->step;` the original loads the GAME pointer before the flags word, while the draft loads the flags first and swaps the two FP registers of the fmadds. Fix: read the global's field into an f32 local initialised at its declaration, before the `|=` statement (`f32 step = GAME->step; p->flags |= n; p->x += a * step;`).
- `fn_800EC52C`: Symptom: before a call whose int result is ignored, the original has `li r4` before `li r3`, prodg_sched.py reports a tie on every rule, and the block falls through into a tail shared with another path. Fix: write that tail (here the bit clear and fn_8019C7CC(e)) in full in both the if and the else arm; the later call in the same block gives `li r4` one more dependent, so it is scheduled first, and cross-jumping merges the tails again.
- `fn_800F9DD4`: Symptom: a counted loop with an early exit near its top comes out with that first test copied in front of the loop and again at the bottom (4-6 instructions too long), while the original runs the test once at the loop's start and branches back to it. Fix: if nothing follows the loop, leave with `return;` instead of `break;`.
- `fn_800FAE18`: Symptom: a limit is stored to a field and then used to clamp another field, and the original loads the same constant twice (`li r0,7; sth; cmplwi r9,7; ble; li r0,7; sth`) where `if (a > 7) a = 7;` reuses the register and is one instruction short. Fix: clamp against the field just written, `p->max = 7; if (p->n > p->max) p->n = p->max;`.
- `fn_8018CB38`: Symptom: one function loads a list's count with `lha 2(rX)` while a neighbour reads the same field as a u32 with `lwz 0(rX)`. Fix: keep the field u32 and write `s16 count = list->count;`, because the compiler narrows the load itself and no separate s16 field or cast is needed.
- `fn_8018D1FC`: Symptom: a u16 flags field is loaded with `lhz r0; mr r3,r0`, copied again after a join (`mr r11,r3`), and a multi-bit test there is `rlwinm r0,r11,0,16,18; cmpwi r0,0`, while a local `flags` gives one register and `andi.`. Fix: drop the local and read `group->flags` directly in every test.
- `fn_80073080`: Symptom: a value is stored to two entity fields and to the y of three constant stack vectors, and the draft's entity stores and last vector's y/z stores come out interleaved in the wrong order, although the original has the entity stores in the middle of the vector stores. Fix: write the entity assignments before the vector initialisers (value260 first, then position.y), not after them just before the call.
- `fn_800733FC`: Symptom: a run of stores of different integer constants to an entity (li r10,0; li r11,1; li r9,20000) has the right instructions but the constants' registers and the stores are rotated. Fix: permute only those integer assignments; here the store the original issues first (the s16 one) had to be the last of them in the source, with the other two in the original's order.
- `fn_800C5D6C`: Symptom: `Unsplit data in .rodata from A to next split B` after adding a unit, although every function between A and B is already linked. Fix: one of those neighbours loads the orphan constant through `extern f32 lbl_X[]`; replace that with the float literal and add the matching .rodata range to the neighbour's splits block.
- `fn_800C6528`: Symptom: the original has one shared store after an if/else that sets the same field in both arms, but the draft emits the store twice. Fix: keep the assignment in both arms and move it earlier among each arm's statements (here second of three), so both arms end in the same store and the compiler merges them; a temporary stored after the join gave a worse match.
- `fn_800C3294`: Symptom: a search loop that fills the first free slot and breaks is `li r0,N; mtctr; ... bne next; <store>; b exit; next: addi; bdnz` in the original, but `for (i = 0; i < N; i++) { if (...) { ...; break; } }` moves the break block out of the loop, peels the first load and counts with cmpwi. Fix: write `i = 0; do { if (...) { ...; break; } } while (++i < N);` (leaving the `for` with a `goto` to a label right after it gave the same code), which keeps the block inside and the ctr loop.
- `fn_800C35F4`: Symptom: the frame is 16 bytes too small and one saved register is missing, while the original computes a struct member's address (`addi r27,r31,44`) before the branches although only the last call uses it. Fix: set a local pointer to the member (`mtx = e->mtx;`) right after the struct pointer and pass that local to the call.
- `fn_800C42C4`: Symptom: the low byte of a word field already in a register is tested with `clrlwi r0,r11,24`, but `(u8)e->field == 0xFD` on a pointer-typed field reloads it with `lbz r0,off+3(r3)`. Fix: declare the field s32 and write `(e->field & 0xFF) == 0xFD`.
- `fn_80067B04`: Symptom: an integer 0/1 flag from a comparison with a constant is `cmpwi cr7,r0,2; cror cr7un,cr7eq,cr7gt; mfcr; clrlwi 31` in the original, while `flag = x >= 2;` is folded to `x > 1` and gives `cmpwi cr7,r0,1; mfcr; rlwinm rN,rN,30,31,31`. Fix: write `if (x >= 2) flag = 1; else flag = 0;` (or `flag = 0; if (x >= 2) flag = 1;`); the reversed test `if (x < 2) flag = 0; else flag = 1;` still gives the folded form.
- `fn_80068610`: Symptom: a field updated with a call result (`e->f += g(e->f, c ? a : -a, k)`) is stored and then reloaded at once by the next statement, and each arm of the preceding if/else also loads the same other argument (`lfs f3` twice), while a draft with a `target` local reuses the register and is two instructions short. Fix: write the whole `e->f += g(...)` statement in both arms; the call and store are cross-jumped into one tail and the reload after the join stays.
- `fn_800F47C8`: Symptom: `crclr cr1eq; bl memset` on a local struct is followed by stores of the function's parameters; with an explicit memset and field assignments, the store of a parameter that is also a later call argument comes last and the callee-saved registers are permuted. Fix: write one non-constant initialiser (`PartModel model = { type, value4, id, ..., { x, y, z }, value24, 0, group };`), for which ProDG emits the memset itself when some bytes are not covered, and pass the parameter, not the field, to the call.
- `fn_800D8B9C`: Symptom: in a run of stores through the global Game pointer, a u8 store is emitted first, yet the u16/u32 stores after it still use the same pointer load, while the draft reloads the pointer before them. Fix: write the u8 store last in that group (the scheduler moves it up) and chain equal u16 stores as `g->a = g->b = 500;`, which gave the original order a-then-b where separate a, b statements gave b-then-a.
- `fn_801A4C60`: Symptom: `lhax r0,base,idx; add idx,base,idx` where the original has the index first (`lhax r0,idx,base; add idx,idx,base`), when several members of one array element are read. Fix: drop the element pointer local (`T *p = &base[*(u16 *)data];`), keep the index in a `u32 index` local and write `base[index].x`, `base[index].y` each time.
- `fn_801A4FD4`: Symptom: a call result rounded up to 32 is tested as `clrrwi. r30,r3,5` in the draft, one instruction short of the original's `addi r3,r3,31; cmpwi r3,0; clrrwi r30,r3,5`. Fix: keep the unmasked sum in its own local, `s32 size = fn(...) + 31; used = size & ~31; if (size < 0)`.
- `fn_800ECE84`: Symptom: a two-value test at the end of a function is `beq; beq; blr` where the draft (`||` or stacked case labels) gives `beq; bnelr`, and a constant's `lis` sits in the block before the branch that guards its use. Fix: give each case its own copy of the body; this extends the fn_800AB2D0 entry, and both differences went away together.
- `fn_80090270`: Symptom: a function with several initialised local arrays has the right instruction count, but the constant of a tiny array (`u8 types[2] = {0x9C, 0x9D}`, one `li/ori/sth`) is built too late and the saved registers are shifted, although its stack offset is already right. Fix: move that array's declaration before the larger ones; an array of 4 bytes or less gets its stack slot after the larger arrays wherever it is declared, so its offset says nothing about declaration order, while the position of its constant in the entry block does.
- `fn_80122AB8`: Symptom: a loop over a global struct array that passes the element's address to a call keeps a separate counter (`cmplwi rI,3; ble`), while the original has no counter and ends in a pointer compare (`cmplw rP,rEnd; ble`), with the field test still an indexed load (`lhzx`). Fix: keep `u32 i; i < 4` and set a local pointer at the top of the body (`track = &array[i];`), then pass that pointer to the call; writing `&array[i]` in the call keeps the counter, and walking the pointer with `track++` loses the lhzx.
- `fn_80122EE0`: Symptom: a loop is entered with `b TEST` over a single store that sits at the loop top (`stw zero,f(r)`), and the last branch jumps back to that store, while nested `while` loops test the field twice and come out 2 instructions long. Fix: write one `while (1)` in which the `if (p->f == 0) {...}` arm ends in `continue;`, followed by the subtraction, `if (p->f > 0) break;`, and `p->f = 0;` as the last statement; an if/else or a `return` in place of the `break` was not enough.
- `fn_800D5FC4`: Symptom: a compare with no branch after it sits right before a store of the same register (`cmpwi r4,-1; stb r4,OFF(r6)`). Fix: write `if (v != -1) g->f = v; else g->f = -1;`, because both arms merge into one store and the jump is deleted, but the compare stays.
- `fn_8018B92C`: Symptom: three fields get the same float constant in both arms of an if/else (`a = b = c = k`), every instruction is right but one of the three stfs is out of place, and neither the original's store order nor its reverse fixes it. Fix: try all six orders of the chain; here stores to 0x2EC, 0x1DC, 0x194 came from `f2EC = f194 = f1DC = k`.
- `fn_800C7134`: Symptom: right after the first bl, a pointer derived from a parameter is computed into a callee-saved register (addi r30,r31,276) that no later call needs, and the original's frame is 16 bytes larger with one more saved register than the draft, which uses a volatile register. Fix: initialise that pointer in its declaration, before the call (EffectData *data = &effect->data; fn(effect);); the addi still comes out after the bl.
- `fn_801234CC`: Symptom: a small byte message built on the stack is stored as `stb r0,8(r1); stb r9,1(r30); stb r11,2(r30)` with `addi r30,r1,8` kept for the call and the constants reloaded before the second message, while a `u8 message[3]` local gives plain 8/9/10(r1) stores and keeps the zero in a saved register. Fix: make the local a 4-byte struct (three u8 fields plus a u8 pad), the size alone changes how its address is formed; and use one function-scope `enabled` for both interrupt sections, not an inline helper, to get the saved registers in the right order.
- `fn_80123764`: Symptom: a search loop over a global struct array that returns the element is compiled with `bdnz` or an indexed return value, while the original walks two pointers and ends in `cmpw rP,rEnd; ble`. Fix: assign `track = &array[i];` as the first statement of the loop body, then test and return `track`, with an s32 counter (u32 gives cmplw).
- `fn_80123828`: Symptom: in a variable-length number reader the byte is loaded into r0 and its mask goes to r9, while the original loads into r10 and masks into r0. Fix: declare the byte local as u32 (or s32) instead of u8.
- `fn_80008278`: Symptom: a test of a global flag word (`lwz r0,lbl; andi.`) comes after a whole run of field stores in the original, but the draft loads it among them, and the zero stores use two registers (one for s16/u8, one for s32). Fix: read the word through a pointer (`u32 *flags = &lbl_803381B4; if (*flags & N)`), which makes the load wait for every store, and write the zero stores in the order s16, s32, s32, u8 last, so the u8 shares the s16's zero and is issued first as the last use of the struct pointer.
- `fn_80008820`: Symptom: the only difference is the target of one `b` into tail-merged `li r4,0; bl` call blocks, where the draft jumps to the second copy and the original to the first. Fix: write that one `if (x == 0) f(0, 0); else f(2, 0);` as a single call with a conditional argument, `f(x == 0 ? 0 : 2, 0)`, and leave the others as if/else.
- `fn_8000B6C4`: Symptom: after a wait loop on a volatile flag (`lhz; andi.; bne`), the original loads a fresh `li r0,0` for the next zero store and the `andi.` result goes to a scratch r9, while a draft with `while (flags & 1) {}` reuses the masked value in r0 as the zero and is one instruction short. Fix: write the wait as `for (;;) { if (!(state->flags & 1)) break; }`, after which the compiler no longer reuses the masked value (`do {} while` and `!= 0` forms did not help).
- `fn_8000BE1C`: Symptom: a table search with an early `break` should end in `addi ptr; bdnz` with the found-case body placed out of line, but `for (i = 0; i < N; i++, entry++)` gives a `cmpwi`/`bgt` loop entered in the middle, and indexing the table gives an extra pointer copy. Fix: write it as `count = N; do { if (...) { ...; break; } entry++; } while (--count != 0);` with the table and game pointers in locals.
- `fn_80126028`: Symptom: a u16 global is loaded with lhz, copied with a plain mr, then both extsh and clrlwi 16 are taken from the copy, and a later value is copied by mr before its extsh; scalar u16/s16/s32 locals fold these away. Fix: make the field and the locals a union { u16 u; s16 s; }, which GCC keeps in a halfword-mode register, so each read of a member emits its own extension.
- `fn_8012608C`: Symptom: a clrlwi rX,rY,24 and the slwi rX,rX,8 that uses it stay separate instead of merging into one rlwinm (seen on fn_80126028). Fix: reuse one variable, so the source of the mask is overwritten between the two: high = low & 0xFF; low = seed + low; high = (low & 0xFF) | (high << 8).
- `fn_80126138`: Symptom: a loop p->array[i] = 0 matches except that the pointer starts at the last element and steps by -4, where the original steps by +4. Fix: GCC reversed the loop because the counter is a signed int compared with <; declare the counter u32 (or compare with !=).
- `fn_80060868`: Symptom: an absolute-value test against a computed limit has its own `fcmpu` in each arm (`fneg f0,f1; fcmpu f13,f0` and `fcmpu f13,f1`), while `expr >= (x < 0.0f ? -x : x)` shares one compare and `(x < 0.0f ? -x : x) <= expr` gives two compares with swapped operands. Fix: put the limit in its own f32 local and keep it on the left, `limit = field * k; if (limit >= (x < 0.0f ? -x : x))`.
- `fn_801A7E7C`: Symptom: a product such as `row / 4 * 4 * width` inside a larger sum should be `clrrwi r0,rX,2; mullw r0,r0,width`, with the clrrwi result shared by `row % 4`, but the draft gives `srawi` and a multiply by `width << 2` because the constant 4 is folded into the other factor. Fix: hold the rounded value in its own local declared after the first part of the sum and add the product in a separate statement (`s32 t = ... + row % 4 * 4; s32 blockRow = row / 4 * 4; t += blockRow * width;`); declaring blockRow first moves the whole block's instructions.
- `fn_80005108`: Symptom: only two entry-block instructions are swapped, a pointer local's `lwz` from Game and the `addi rX,r1,off` that sets up an initialised local array's copy. Fix: keep the pointer locals above the array and permute their declaration order among themselves; here the load that comes first in the original had to be declared after the other Game load (target, then record).
- `fn_8000AE90`: Symptom: two consecutive flag tests (`andis. r11` then `andis. r10`), whose zero results are later stored as `= 0`, come out with r10 and r11 swapped, while every instruction is otherwise in the right place. Fix: swap the source order of the constant stores in the block that uses the first zero (`stage = 2; step = 0;` instead of `step = 0; stage = 2;`); the emitted order stays the same but the registers change.
- `fn_801193A0`: Symptom: a callee that takes an argument is called with no visible setup of r3, and a value loaded at function entry sits in r3 instead of the usual r0. Fix: the entry value is that argument, still live on this path; keep it in a local (`s32 chan = menu->chan;`) and pass it (`CARDGetResultCode(chan)`) instead of declaring the callee `(void)`; fn_8011960C has the same shape and probably needs no goto matching aid.
- `fn_800CEFF4`: Symptom: only the operand order of the add in a halfword `arr[i] += n` is wrong (`add r0,r0,r10` where the original has `add r0,r10,r0`), while a word total that adds the same n already matches. Fix: declare the local n as s16 with an s16 array (or u16 with u16) instead of s32.
- `fn_800F2104`: Symptom: `VJ add` passes the strict check but the build fails with `Unsplit data in .rodata from game/FN.c ... to next split`, because a linked neighbour still loads the constant in that gap as an extern `lbl_`. Fix: rewrite that neighbour with the float literal and run `VJ add SLOT NEIGHBOUR FILE.c`, which gives its unit the missing .rodata range; then run one `VJ finish SLOT FN`.
- `fn_800D3E98`: Symptom: a call argument `digit + K` comes out as `mr r3,rN; addi r3,r3,K` in the original but as one `addi r3,rN,K` in the draft, and the registers of the preceding `% 10` or `/ 10` are rotated. Fix: don't cache the s16 result in a local; write the expression out in both the compare and the store (`if (e->ones != e->v % 10) { e->ones = e->v % 10; f(e->ones + K); }`) and read the field back for the argument.
- `fn_80100D68`: Symptom: early in a function returning 0/1, two alternative calls each keep their own `bl` followed by a branch to one shared `li r3,1` placed after a later `if (g(e)) return 1;`, while a draft with `return 1;` in both arms merges the calls into the last `bl` of the function. Fix: write `if (x) f(a); else f(b); return 1;` with a single return after the if/else.
- `fn_800FE664`: Symptom: a u8 field is tested and then passed to a call as `lbz r4; clrlwi r0,r4,24; cmpwi r0,255; ... bl`, while the draft compares r4 directly and is one instruction short per test. Fix: declare that callee parameter as u16 or s16 in the calling file; the argument is then widened through a halfword, so cse no longer shares the compare's zero-extended copy (a cast to s16 at the call does not work).
- `fn_800FF894`: Symptom: in `x->f = n * A + B` with an int-to-float n, the two constants' FP registers (f11/f12) are swapped and B comes before A in the constant pool. Fix: write `x->f = B; x->f += n * A;`; the first store is removed, but B is then loaded first (used in fn_800FF638).
- `fn_800DFDBC`: Symptom: the original has `fadds f0; fmr f1,f0; stfs f0` in one arm and `lfs f1, constant` in the other, but a draft with two `return` statements computes straight into f1 and moves the constant arm to the front. Fix: assign both arms to one f32 result local with if/else and return it once at the end.
- `fn_800DFE40`: Symptom: a float test that skips the rest of a loop body is `cror so,eq,gt; bso` in the original, but `if (x < limit) { ... }` gives a plain `bge`. Fix: write it as `if (x >= limit) continue;` with the body after it.
- `fn_8009661C`: Symptom: a field that is read with lha everywhere else (switch, compares) is loaded with lhz straight into the argument register of a call, while the draft gives lha. Fix: keep the field s16 and declare the callee's parameter u16; the callee's own code did not change (fn_8009681C).
- `fn_800970B0`: Symptom: a loop hoists one float constant too many (extra saved FPR, larger frame) and the draft takes the member array's address in a local pointer before the loop. Fix: index the struct member inside the loop (e->parts[i]) and declare the loop's locals in its body, so the constant used once stays in the loop.
- `fn_80190690`: Symptom: `p->f = A; if (flag) p->f = B;` has the right instructions, but the original keeps A in r11 (`li r11,10; sth r11`) where the draft uses r0 or r9. Fix: write `p->f = A; if (!flag) p->f = A; else p->f = B;`, which keeps A live across the branch and whose repeated store does not appear in the output (probably deleted after register allocation); if the store must also come before the next load of a global pointer, write it through a local `s16 *q = &p->f;`, because a plain scalar store may alias that load while a struct field store does not.
- `fn_800DE4D4`: Symptom: a compare on floats already in registers has extra copies, `fmr f0,f11; fabs f0,f0; fmr f13,f12; fcmpu`, while the draft gives `fabs f0,f11; fcmpu` and is two instructions short. Fix: use the double `__builtin_fabs(x) > y` instead of `__builtin_fabsf`; the `fmr`s are the float-to-double conversions, and they disappear into the `lfs` when the operand is loaded from memory.
- `fn_80109E14`: Symptom: in a run of constant stores ending in `p->flags |= 0x10000011` (lwz/oris/ori/stw), the only difference is that the original issues the last constant's `li` before the `ori`, while the draft issues the `ori` first, and no statement order fixes it. Fix: load the field into a local at the top of the block, OR it in two statements (`flags |= 0x10000000; flags |= 0x11;`) and store it last; the likely reason is that an insn that reads and sets the same register has no last use, so its first-pass register weight is 1 instead of 0 and it ties with the `li`.
- `fn_801029F8`: Symptom: two arms of an if/else each load the same u8 and test a different bit (`andi. 2; b` / `andi. 1`), share one `beq` and then `ori` the loaded register, while a `?:` condition adds an `mr` in each arm. Fix: write the whole tail (`|= 0x80`, the call, `return`) inside both arms and let cross-jumping merge it from the `beq` on.
- `fn_801038C8`: Symptom: in `case 0` of a switch on a u8, the first u8 zero store uses the switch register but the later u8 zero stores share a fresh `li r10,0`, while the draft stores them all from the switch register. Fix: write the first u8 store, then u32 and u16 zero stores, and only then the other u8 zero stores; after that, sorting the statements by field offset as far as the match allows gives a readable order.
- `fn_800EAF64`: Symptom: in `if ((p->a == 1 && p->b != K) || p->a == 2 || p->a == 6) f();` the original loads p->a again (`lbz r0` twice), while the draft keeps it in r9 for all the tests and is one instruction short. Fix: write two arms with the same body, `if (p->a == 1 && p->b != K) f(); else if (p->a == 2 || p->a == 6) f();`; the reload comes back and the two calls are still merged into one.
- `fn_800BD7F0`: Symptom: the original converts a u8 field to float with `xoris r0,r0,0x8000` and the signed double 0x4330000080000000, but a draft that first copies it to a local (`f32 a = e->alpha277;`) has no `xoris` and is one instruction short. Fix: use the field directly in the float expressions (`if (e->alpha277 <= 12.0f) ... else e->alpha277 -= step * 12.0f;`) or cast it to `(s32)` in the assignment, since a direct u8-to-f32 assignment uses the unsigned conversion.
- `fn_8006FE90`: Symptom: a compare with no branch after it, and a pointer field is loaded again although only a store to another field of the same struct lies between. Fix: write an if/else whose two arms contain the same statement and put the next statement after the join, because the join label makes the compiler forget the loaded pointer (fn_8006FE90).
- `fn_800091D4`: Symptom: each switch case loads the same global pointer into the same register and one shared store after the switch uses that register without reloading, while the draft either reloads the global at the join or, with the store repeated in every case, merges one store too many. Fix: assign the global to one function-scope local at the start of every case (`card = lbl_X;`), write the shared store once after the switch through that local, and use a goto for the path that skips it.
- `fn_8015BBF8`: Symptom: a later `= 0` store uses the register of an NULL-tested call result (`mr. r30,r3`, `sth r30`), while the original tests the call with `cmpwi r3,0` and stores the zero from an earlier `andi. r30,r0,MASK; beq`. Fix: assign the call result to the pointer variable that the next call overwrites (`entity = f(9); if (entity == NULL) { entity = f(8); ...`) instead of testing `f(9) == NULL` directly, so its known zero is gone by the store and the older zero register is reused.
- `fn_8015C9E0`: Symptom: in a tail shared by two switch cases, the state byte's register and the `lis` of a float constant are swapped (`lbz r11; lis r9` against the original's `lbz r9; lis r11`). Fix: write the float store before the increment (`e->timer = 0.0f; e->state91++;`), although the original issues the `stb` first.
- `fn_8011C75C`: Symptom: a byte is loaded and compared (`lbz; cmpwi r0,0`) and an unconditional `b` follows, so the compare looks dead; elsewhere a flags register is stored a second time unchanged. Fix: write an if/else whose two arms are the same statement (cross-jumping merges them but keeps the compare), and write the repeated `flags |= 4` after the other field's store, because before it the draft reloads a global's float field.
- `fn_8007B5E8`: Symptom: a branch enters a shared call tail at `li r4` and only the other path has its own `mr r3,r31`, while the draft emits an extra jump or store. Fix: write the path that lacks the `mr` first as an early-return `if` (`if (a != -1) { f(e, 1, 0); return; }`), because it falls through from entry where r3 still holds the parameter, then write the second test with its own copy of the call.
- `fn_800C9CAC`: Symptom: the draft lacks only an `mr r3,r31` before the first call after entry, because r3 still holds the parameter, and rewriting the condition itself (nested ifs, switch, flag local, inline helper) does not bring it back. Fix: write the null check as an early return with its own copy of the shared tail (`if (p == NULL) { e->state++; return; }`) instead of wrapping the body in `if (p != NULL) {...}`; the extra copy is merged away later and the `mr` stays, with no r3-clobber aid.
- `fn_800CB530`: Symptom: `VJ add` fails with dtk's `Unsplit data in .rodata from game/A.c ... to next split`, a 4-byte gap whose constant an already linked neighbour loads through an `extern f32 lbl_X[]`. Fix: replace that extern with the float literal in the neighbour's source and run `VJ add` on the neighbour again so that its unit owns the constant; with a gap on both sides, the first re-add still fails but stays in place, and the second one builds.
- `fn_800C90CC`: Symptom: an if/else-if chain where each arm compares against its own constant and then jumps to one shared conditional branch (`cmplwi N; b L; ... L: ble end`), while a combined `(a && x) || (b && y)` condition gives different branches and registers. Fix: write `if (a) { if (x) act(); } else if (b) { if (y) act(); } ...` with the action repeated in every arm (a static inline helper works); the compiler merges the copies from the branch on.
- `fn_800E9F74`: Symptom: a float accumulator kept in a loop and then multiplied into the return value lands in f1 (`fdivs f13,f1,f11; fadds f1,f13,f0`), while the original keeps it in f12 throughout (`fdivs f12,f12,f11; fadds f12,f12,f0`) and only the converted factor is in f1. Fix: use one variable for both loops and write each step as its own compound assignment (`x /= 10.0f; x += d;`, then `x += whole; return x * sign;`) instead of one expression.
- `fn_800EAC14`: Symptom: a guarded `return a > b;` ends in the original with `b END; li r3,0` as a separate arm, but the draft puts `li r3,0` before the branch (one or two instructions short) or, with `&&`, keeps the result in r31. Fix: write the guard as an early exit first (`if (flags & n) return 0; return a > b;`) instead of `if (!(flags & n)) return a > b; return 0;`.
- `fn_800DEB10`: Symptom: a small wrapper that only forwards its arguments to one last call matched only with register pins on two arguments. Fix: declare it with the callee's real return type and write `return fn(...)`, with typed pointer parameters; the pins are then unnecessary (fn_800DEAA8).
- `fn_800DEC64`: Symptom: in vector maths writing to an out pointer, the original stores the constant y first and then z and x without rereading any input, while the draft reloads an input field after the first store. Fix: put all coordinate differences in initialised locals before the first test and compute both results into locals before any store; then try the order of the difference declarations (here ac, ab, cd).
- `fn_8010D06C`: Symptom: a parked draft has the right shape but a long run of zero-field stores comes out in the wrong order, with the state byte in the wrong register. Fix: find a linked sibling handler that resets the same fields (here fn_8010CA54, found by grepping for the shared callee fn_800D73B8), copy its struct and source store order including state92++ last, then move any single store that is still out of place.
- `fn_8007B368`: Symptom: a field is loaded and tested (`andis.`/`cmpwi`) but no branch follows and the result is never used. Fix: write an if/else on that test with the same statement in both arms; the compiler merges the arms and leaves the test behind.
- `fn_801455B0`: Symptom: the original issues a load from the Game object before all of a function's stores, while the draft, which reads that field in its last statement, loads it after them. Fix: read the field into a local in the declarations (f32 step = lbl_803381B0->value52484;), since a load through another pointer cannot be scheduled above stores that come earlier in the source.
- `fn_801468B0`: Symptom: both arms of an if/else load the same constant into a saved FP register (f31), and a call after the join uses it, while the draft reloads the constant there. Fix: write that later call in both arms so the compiler merges the copies; the sign is that the later call's own constant sits in the pool before the else arm's constant.
- `fn_8019D208`: Symptom: in a run of constant stores, the store of a constant used only once (`li r0,2; stb`) is issued last in the original, but writing it last in the source makes it come out early. Fix: write that store first, or in the middle before the stores that share a constant (both matched on fn_8019D208).
- `fn_8019C6E8`: Symptom: in a linked-list search, the index == -1 path branches straight to the shared `head = e->next` store, while the draft (`if (index != -1) { search }` followed by one common `if (e == head) head = e->next;`) branches to the compare before it. Fix: write `if (index == -1) head = e->next; else { search; if (e == NULL) return NULL; if (e == head) head = e->next; }`, and cross-jumping merges the two stores.
- `fn_8019CB30`: Symptom: a search for the first free array entry with an s16 index enters with `cmpwi count,0; ble` to the return-NULL block, while a `for (i = 0; i < count; i++)` draft gives `cmpw i,count; bge`. Fix: write `i = 0; if (count <= 0) return NULL; p = base; while (p->flags & 1) { i++; if (i >= count) return NULL; p = &base[i]; }` and keep the final `if (i >= count) return NULL;`.
- `fn_80120CBC`: Symptom: in `p->a - p->b > K`, where these are the last uses of `p`, the two loads come out swapped and `p` and an earlier local get the wrong registers (the original reuses p's register for the second load). Fix: read the two fields into locals in the opposite order to the original's loads (`u32 b = p->b; u32 a = p->a; return a - b;`), probably because the scheduler issues the load that ends the pointer's life first.
- `fn_80121238`: Symptom: an array pointer is loaded straight into the register of the element address (`lwz r4,4(r3); add r4,r4,r11`), while `p = &bank->items[i]` loads it into r0 and also swaps the registers of the field test that follows. Fix: write two statements, `p = bank->items; p += i;`.
- `fn_80121C04`: Symptom: the original keeps two zero registers, one for `u16` stores and one for pointer stores, while the draft shares one and saves one register fewer. Fix: write the `u16` zero store before the pointer zero store in the source, even though the original issues the pointer store first (the reverse of the fn_80051CE4 rule for sharing one zero).
- `fn_80113D50`: Symptom: a pointer-walking loop ends with `addi p; bgt exit; cmpwi p,0; bne loop` (counter compared with N-1 earlier in the body), while a draft with `if (++i > 3) break;` loses the null test, peels an iteration or gives `addic.`. Fix: write one two-condition loop, `for (i = 0; i < 4 && p != NULL; i++, p++)`, counter test first; GCC folds that test on entry, so only the null check remains before the loop.
- `fn_80144B70`: Symptom: instructions all right, but the scratch registers of several constant-struct copies at function entry are permuted (r4/r5/r6), while a pointer derived from a global is also computed at entry. Fix: declare that pointer local before the initialised struct locals (`WorkDF20 *work = &GW->workDF20;` first), even though the original emits its load last.
- `fn_800A9F7C`: Symptom: in a chain of range tests that each return table[(call() & 1) + n], separate `return` statements give a short `rlwinm`-only index in each arm (draft 5 instructions short) and the first arm, identical to the last, is kept at the top as `bge` plus its own copy, while the original has `slwi r3,r3,2` in each arm, one shared `lwzx`, and a `blt` straight to the last block. Fix: write one if/else-if/else chain that assigns a local in every arm (`kind = table[...]`, first and last arms identical) with a single `return kind;` at the end; nesting the chain in `if (x >= lo)` instead gives `cror`/`bns`.
- `fn_80129E1C`: Symptom: a float expression cast to u8 and then multiplied shows `fdivs f1; fmr f0,f1; fctiwz` and `clrlwi r31,r9,24; mulli r31,r31,10`, while the draft computes in f0 and puts the clrlwi result in another register or after the multiply. Fix: assign the quotient back to the f32 variable that held the distance, then write `drop = (u8)distance; drop *= 10;` as two statements with `drop` declared u32.
- `fn_80084634`: Symptom: in an `if (a || x <= p->y || (p->y <= k && !b) || p->y >= c)` test whose arms all make the same call, the original loads p->y and at once copies it (`lfs f13; fmr f11,f13; fcmpu f0,f13`), then uses the copy in the later compares, while the draft keeps one register and is one instruction short. Fix: write the later tests as separate `else if` arms that each repeat the call (`if (a || x <= p->y) f(); else if (p->y <= k && !b) f(); else if (p->y >= c) f(); else ...`); the identical arms are merged afterwards but the copy stays, whereas splitting only once, before the `p->y <= k` test, was not enough.
- `fn_8000B110`: Symptom: only the scratch register of an `andis.`/`andi.` flag test differs (r11 against r9), and a later `stb` stores that same register. Fix: on the fall-through path the test result is 0, so the store writes 0 and not the switch value the register held before; write `state->step = 0`.
- `fn_8011A63C`: Symptom: a function's own last constant is already defined as a placeholder in the next unit, and reading it through `extern const f32 lbl_X;` drops the `lis` and reorders the stores around it. Fix: declare it `extern const f32 lbl_X __attribute__((section(".rodata")));`, which gives the same code as the float literal.
- `fn_800A1780`: Symptom: in a run of `load; store` field copies, the store of a float argument that needs no load (`stfs f31`) sits between the load and the store of one copied field, while the draft has it a few fields later. Fix: put that statement directly after the copy it interrupts; the scheduler fills that load's delay slot with it.
- `fn_800A1924`: Symptom: the loop counter's `addi rN,rN,1` is moved to the top of the loop body and the next call's `li r4`/`mr r3` pair is swapped, and only an empty asm barrier after the loop fixed it (fn_800A1B68). Fix: a dead assignment to a local after the loop (`object = NULL;`) has the same effect without asm. Symptom: `cmpwi d; beq L; li r3,A; bne cr4,M; L: li r3,B; M: ... bl; mr r31,r3; cmpwi r31,0` where a `?:` argument gives `mr.`, another frame size and other saved registers. Fix: write the whole call in every arm of nested ifs (`if (d) { if (f) o = fn(A); else o = fn(B); } else o = fn(B);`) and let the compiler merge the tails.
- `fn_800A1DF8`: Symptom: a u16 field is loaded once, range-checked, and then copied with an extra `clrlwi rA,rB,16` before a chain of compares, while a draft with a `u16 type` local lacks that instruction. Fix: drop the local and read the field directly in every condition.
- `fn_80083D50`: Symptom: `VJ add` of a function with a small float pool fails with 'Unsplit data in .rodata from A to next split' although the C matches. Fix: the 4-byte gap belongs to the next unlinked function; add that function too and the build passes, no placeholder or merge needed.
- `fn_80084194`: Symptom: an extra `fmr f13,f12` right after a field load that is compared twice, where one long `if (a || (b && c) || d)` draft is an instruction short. Fix: write an else-if chain that repeats the same call in each arm; the calls merge afterwards but the second field read then goes through its own register.
- `fn_800E6EAC`: Symptom: a function that copies its parameters into a local struct and passes its address has the right instructions, but the saved-register copy of a later parameter (`mr r30,r8`) and an `extsh` come out one slot too early among the `stw rN,off(r1)` stores. Fix: fill the struct with an initialiser list (`T m = {a, b, {x, y, z}, 0};`) instead of field assignments, with the nested vector as a real struct member, because each brace level emits a clobber that delays the stores after it in the scheduler (a union member's braces do too, so test plain fields against nested ones).
- `fn_800E7168`: Symptom: in a long store run, a computed pointer's `stw` comes out before an earlier size store, or after the next load chain, and two scratch registers are swapped (r8/r10) although every instruction is right. Fix: read the pointer chain into a local first (`model = e->ref->model;`), then do the store, then use the loaded field (`offset += ALIGN32(model->count * 12);`), so the store sits between the two loads before register allocation.
- `fn_800F1E68`: Symptom: `li rN,0` appears at function entry and again at the join of two if/else-if arms, then `cmpwi rN,0; beq` tests it although it can only be 0 (m2c prints `if (0 != 0)`). Fix: write a flag local initialised to 0 and assigned 0 again as the last statement of each arm, then test it normally; the compiler keeps both the second `li` and the compare, and the duplicate assignments merge into one.
- `fn_80087CE4`: Symptom: in `if (!(e->flags & A) && x >= K) e->flags &= ~B; else e->flags |= B;` the draft is one instruction too long, with a `mr r11,r0` copy of the flags word that both arms then use, while the original keeps it in r0. Fix: split the && into an if / else-if / else chain on the field and repeat the `|= B` in the first and last arms; the arms merge again and the copy disappears.
- `fn_80129984`: A global's field is reloaded right after a store to another fixed global, while the draft reuses the register. The store target is really a member of a struct array (here lbl_802DDEE4 is lbl_802DDEB4[1].samples), so write it as that struct field instead of a scalar extern.
- `fn_801A9400`: Symptom: in a function with a two-level loop followed by a three-level loop, only the counter registers of the second nest are rotated, and the element address is built as `add` (row+column), `slwi 2`, `add` (plane). Fix: index a flat array per plane (`a[k][i * 64 + j]`, not `a[k][i][j]`), and give the new variable to the OUTERMOST loop, so that the first nest's outer and inner counters are reused as the middle and inner counters.
- `fn_8000F6AC`: Symptom: call arguments derived from a field (`slwi/subf` into r5, `addi` into r7) are computed in the entry block before the state switch's compares, while the draft computes them inside the case and turns `n + 4` into `ori`. Fix: declare each complete argument as its own function-scope local, each from the field (`u32 variant = (e->flags98 & 3) * 15; u32 n = (e->flags98 & 3) + 4;`), instead of one local for the masked value and arithmetic in the call.
- `fn_800194B0`: Symptom: an s16 field is doubled in place with `lhz r0; add r0,r0,r0; sth r0`, but `e->f *= 2;` loads it with `lha`. Fix: write `e->f += e->f;`, which does the addition in 16 bits and gives the `lhz`.
- `fn_8013AC74`: A tiny leaf function copies an odd-sized constant block to its stack frame and returns without using it. It is an empty function with an initialised local array that is never read (u8 table[11] = {...}); no volatile or struct copy is needed.
- `fn_800DCFA8`: Symptom: a function ends in two return arms that share a final store, and the draft has the two arms in the opposite order (`beq` to the failure arm where the original has `bne` over it). Fix: invert the source test, so `if (f() == 0) { zeros; return 0; } A; return 1;` becomes `if (f() != 0) { A; return 1; } zeros; return 0;`; the compiler then puts the failure arm first.
- `fn_80112430`: Symptom: a loop body starts with `if (bit set) break;` and the draft duplicates that test before the loop and at its bottom (a few instructions too many), while the original has it once at the top with a forward `bne` out of the loop. Fix: write `if (!(test)) { body } else { break; }` so the compiler does not roll the leading exit test to the loop's end.
- `fn_80112794`: Symptom: `li r7,0` before the first branch and `mr r9,r7` in the arm that sets an index to zero, where the draft has only `li r9,0`. Fix: initialise both the pointer (`p = NULL`) and the s16 index (`= 0`) at declaration and still assign `index = 0` in the if arm; either initialiser alone does not give it.
- `fn_80069C60`: Symptom: `VJ check` says strict ok, but after `VJ add` main.dol differs because the new unit's pool ends 4 bytes before the next unit's 8-aligned start and that next unit's .rodata is only 4-aligned. Fix: merge that next unit with the following one whose pool holds a double (its .rodata then becomes 8-aligned), editing the source, splits block and Object line by hand, instead of adding a padding placeholder.
- `fn_8006A1A0`: Symptom: a run of independent constant stores and `|=`/`++` updates has the right instructions in the wrong order. Fix: read the source order from the order of the `li` instructions (first use of each constant), keep only statement permutations that respect it, and compile those with match_search.compile_fast; 87 candidates took 4 seconds here.
- `fn_8014858C`: Symptom: a unit whose pool holds a double gets a zero word of padding over the next function's first constant, and merging the next function only moves the problem along. Fix: keep merging the following functions until the pool ends on an 8-byte boundary, including any linked one that loads its constants through extern lbl_ names (turn those into literals), and no placeholder is needed.
- `fn_801A6B70`: Symptom: `cmpwi rX,0; mfcr rN` near the top with no branch, then `mtcrf 128,rN; beq` just before a later loop over rX. Fix: a plain `for (i = 0; node != NULL; node = node->next, i++)` after the calls already gives this when node is a parameter not changed before the loop, so try it without the empty `if (x != 0) { }` aid first.
- `fn_801A80F8`: Symptom: an argument is stored with `stb r4` into a u8 field and the following loop test compares r4 itself, while the draft adds `clrlwi rN,r4,24` and compares rN. Fix: declare that parameter u8 instead of s32, even if linked callers declare it s32.
- `fn_800EE754`: Symptom: two tests of the same flags word in a loop body (`andi. 0x1000; bne` then `andis. 0x20; bne`) collapse in the draft into one test against a `lis/ori` mask, which also shifts the saved registers. Fix: write each test as its own `if (flags & X) { continue; }` instead of joining them with && or ||.
- `fn_80108AD4`: Symptom: two arms call the same function with a different last argument and the original shares a single `bl` right before a common trailing statement (`li r4,0; b L; ... li r4,1; L: bl; lwz; rlwinm; stw`), while a draft that writes the trailing statement once after the if/else keeps two `bl`s (one instruction too long). Fix: repeat the trailing statement after the call in every arm, early-return arm included; the duplicated tails are then long enough for the compiler to merge from the `bl` on, a lone `bl` is not.
- `fn_800658EC`: Symptom: a callee-saved register gets `li rN,0` at entry, a later loop's first bound check is `cmplw rN,count` instead of using the counter, and rN then holds a 0/1 range flag. Fix: give the flag a redundant `s32 flag = 0;` initialiser and assign it after the loop as `flag = a > x && a < y;` (without the initialiser the frame is 8 bytes smaller and the flag sits in r0).
- `fn_801263E4`: Symptom: a loop over `&table[base + i]` that keeps the best element walks one register in the draft, while the original copies the walker at the top of each pass (`mr r9,r11 ... addi r11,r11,32`) and is one instruction longer. Fix: hold the element pointer in one function-scope variable that an earlier search loop (the one that returns it) also assigns, instead of a block-scoped pointer in each loop.
- `fn_80126A70`: Symptom: in `&bank[i].entries[n]` the loaded base pointer goes to a scratch register and the scaled index to r0 (`lwzx r11; add r3,r11,r0`), while the original loads the base straight into the result's register and adds to it (`lwzx r3; add r3,r3,r9`). Fix: write it in two steps, `p = bank[i].entries; p += n;`; in fn_80126B14 the same split for several pointers built from header offsets fixed the registers of the whole block.
- `fn_8019C090`: Symptom: a free-entry search shows `addi r0,rI,1; extsh rI,r0`, tests entry 0 before the loop and repeats `cmpw rI,count; bge fail` after it (fn_8019C090, fn_8019C378; linked fn_8019BFA8 has the same shape but was matched with register pins and gotos). Fix: plain C with no pins, `s16 count = GAME->n;` first, then `for (i = 0; i < count; i++) { p = &GAME->list[i]; if (!(p->flags & 1)) break; } if (i >= count) { OSReport(...); return NULL; }`.
- `fn_80007970`: Symptom: a counted loop whose first pass is peeled, then runs `addi i; cmpw limit; bgt out; test; bns out; body; b top` with an unconditional branch at the bottom, while `i < N && cond`, `if (!cond) break; body;` and `while` with a break all give a conditional branch at the bottom or bdnz. Fix: write the body as `for (i = 0; i < N; i++) { if (cond) { body; } else { break; } }`, with the break in the else arm.
- `fn_80008058`: Symptom: a loop that copies structs with an inline memcpy computes `addi rX,i,1` before the copy and does `mr i,rX` after it, which fn_8011828C.c reproduces with a separate `next` variable as a matching aid. Fix: try a plain `i++` loop first, because fn_80008058 matches with it when the index is also stored in the body (`slots[i].number = i`); the `next` variable was not needed there.
- `fn_800E0FF0`: Symptom: a later failed test branches backwards to the `li r3,0; b end` of the first early return, while drafts with several `return 0;` statements put that block at the end or duplicate it. Fix: put a label on the first `return 0;` inside its if block and `goto` it from the later test.
- `fn_800E2BD4`: Symptom: every instruction is right, but two byte/word loads near the function's start have their scratch registers swapped (r0/r9) and the locals they feed sit in other registers (r7/r9 against r9/r11), in a function with both float and int parameters. Fix: move the float parameters in front of the int ones; the entry moves of the float registers count as instructions during register allocation even though they leave no trace in the final code.
- `fn_800E2F00`: Symptom: the original loads and compares a field (`lwz r0; cmpwi r0,0`) with no branch after it, and a global is reloaded a few stores later. Fix: write an if/else on that field whose arms make the same stores (one from a variable known to be NULL, one from the literal) in the same order; the arms are merged only after register allocation, so the compare stays.
- `fn_80126248`: Symptom: the original adds an embedded member's offset separately (`mulli; add r3,r3,base; addi r3,r3,0x24`) before a call, while passing `table[i].member` folds the offset into the table address and is one instruction short. Fix: take the element's address into a block-scoped local first (`T *t = &table[i]; fn(t->member, ...)`).
- `fn_801262CC`: Symptom: after `if (p->flags != 0) return NULL;` the draft reuses the tested register as the zero for later `stb`/`stw` stores (and `li 1` comes before the load of the next test), while the original has separate `li rN,0` for each width. Fix: write the two-way constant store in between as `if (c) p->f = 2; else p->f = 1;` instead of `p->f = c ? 2 : 1;` or a default store followed by an `if`.
- `fn_80126350`: Symptom: two pairs of stores share the same two constants (`stw 0,0x14; sth -1,0x1A` early and `stw 0,0xC; sth -1,0x18` at the end, other stores between them) and the draft issues the pairs in swapped places. Fix: write the pair that comes out last FIRST in the source, then the early pair, then the single-use constants (also fn_801262CC).
- `fn_8009E47C`: Symptom: a float read through a global pointer (GAME->value52484) and a field load are scheduled in the wrong order around a run of float stores, although every instruction is right. Fix: read the global's float into a local at the top of the function and do the update that uses it (`e->timer += e->rate * step;`) as the last statement, and when one value is stored to two fields, assign the field whose store comes later first and copy it to the other.
- `fn_8009F3C4`: Symptom: only an argument's `extsh`/`mr` and one stack-struct store issued in the same cycle are swapped, and no statement order fixes it. Fix, as a last resort: `__asm__("" : "=m"(rec) : "m"(rec));` after the last store to the struct, which emits nothing but ranks all of its stores above the argument move without changing registers.
- `fn_8009F4E8`: Symptom: a parameter that is stored to a stack struct and also passed sign-extended to a later call gets the lowest saved register, and its store comes last in the run of stores. Fix: declare `s16 shortId = id;` at the top, before the memset call, and pass that local; combine cannot move the extension across the call, so the parameter dies at its store and takes the first saved register.

## ProDG: embedded pointer arrays preserve loop-base setup after a call (2026-12-15, first used on fn_8014355C)

- Symptom: indexing a pointer array at object+0xD8 through a cast emits an
  extra per-iteration address addition; an explicit array-base local fixes the
  loop but hoists its `addi` before the preceding call.
- Cause: the expression's representation affects loop-base scheduling. Moving
  the local assignment below the call or the intervening flag store did not
  keep its final instruction there.
- Fix: declare an embedded `void *parts[3]` field at 0xD8 in a partial struct
  and index `e->parts[i]` directly. ProDG then creates the saved array-base
  register after the call, matching all 92 instructions without bindings.
- See: `src/game/fn_8014355C.c`.

## ProDG inline byte selectors: assign the narrowed sum back to the wider local (2026-12-13, fn_8011D850)

- Symptom: an item-ID selector has `clrlwi r0,r9,24` before its tests and
  `clrlwi r9,r9,24; addi r9,...; sth r9,...` in the arithmetic arm. A `u8`
  local removes both masks; a wider local with casts only recovers the first.
- Cause: the narrow conversion and the assignment back to the wider parameter
  survive differently through ProDG's optimization passes. This is a measured
  source form, not proof of the original helper declaration.
- Fix: an inline helper taking `u16 n`, tests on `(u8)n`, and the arithmetic arm
  `n = (u8)n + base; table[index].id = n;` reproduces both masks and the in-place
  register update. Direct `table[index].id = (u8)n + base` does not.
- See: `src/game/fn_8011D850.c`, `update10` / `update12`. Both paths are byte-exact after the fix.

## ProDG: a store through a cast pointer holds back later loads; a struct field does not (2026-12-19, first used on fn_80152220)
- Symptom: every instruction right, two swapped (a global-pointer load such as `lwz r11,GAME` comes a
  cycle or two late, after a constant load that the original has later). Reordering statements,
  locals, barriers and 8,000 search compiles did not move it.
- Cause: the scheduler makes a load wait the store's latency (2 cycles) when the compiler thinks the
  two may overlap. Its rule (alias.c, `true_dependence`) depends on how the source spells the access:
  a store to a struct member at a varying address (`p->field`, `mem/s` in the RTL) cannot overlap a
  scalar at a fixed address (a plain global); a store through a cast pointer
  (`*(f32 *)((u8 *)p + N)`) is not a struct member, so it may overlap anything. With the cast the
  load of the game pointer waited on `other + 0x184 = 0.0f`; as `other->position184.x = 0.0f` it
  did not, and was ready one cycle earlier.
- Fix: write the fields as fields of a typed struct. `tools/prodg_sched.py FILE.c` names the store
  and the load when this is the cause ("X is a store and Y a load, and the compiler assumes they
  may overlap").
- See: `src/game/fn_80152220.c`.

## ProDG: read the scheduler's own trace instead of permuting statements (2026-12-19, first used on fn_80152220)
- Symptom: a draft has the right instructions in the wrong order and no source reordering fixes it.
- Cause: the order is decided by GCC 2.95's haifa scheduler, twice (before and after register
  allocation), from a dependency graph and these rules. Ready insns are sorted by:
  1. priority, the longest latency path from the insn to the end of its block. A true dependence
     costs the producer's latency (a load or a store 2, most others 1, 4 into a jump or call through
     a register); any other dependence costs 1, and so does one into inline asm or a USE.
     First pass only: an insn that creates a register set nowhere else and still live at the end
     of the block has its priority raised, when it becomes ready, to that of the insn whose issue
     made it ready. This is why a pointer loaded once and used across blocks jumps ahead.
  2. first pass only: register weight (SETs and CLOBBERs in the insn minus registers whose last
     use it is), lower first;
  3. an insn that does not wait on a slow result of the insn issued last (rare);
  4. the number of insns that depend on it, more first;
  5. original position.
  Two insns are issued per cycle, but only one load or store.
- Fix: `python3 tools/prodg_sched.py FILE.c` compiles the draft with `-da -fsched-verbose-5 -dp`,
  compares with the original and says, for each out-of-order pair, which pass decided it, whether
  both were ready and which rule won, with the latency path behind each priority. `--why A B` asks
  about two insn numbers, `--block N` prints a block's table and every cycle, `--list` every
  instruction with its insn number, `--selftest N` checks the rules. The rules are checked on every
  run against the compiler's own printout: on 1,200 linked functions they reproduce every
  ready-list order (25,851), every ready time and all but 6 of 104,781 priorities. Not explained:
  moves between blocks of a multi-block region, and which unit is busy.
- See: `tools/prodg_sched.py` (its docstring has the details); `tools/rtl_dump.py` for the raw dumps.

## CodeWarrior: reading the register allocator instead of guessing (colouring order, the 29-neighbour rule, ghosts) (2026-12-12, first used on fn_801F20A8 and fn_801F29C8)
- Symptom: right instructions, wrong registers, and declaration-order searches plateau (60,000
  orders of `fn_801F20A8` never got more than 13 of 18 pixel registers).
- Cause: the allocator is a graph colourer and its order can be worked out. Every value is a
  virtual register, numbered: arguments, then named locals, then compiler temporaries, in
  creation order. Each sweep removes the values that have fewer than 29 live neighbours; values
  removed later are coloured earlier. Colouring hands out the lowest free register among r0,
  r3 to r12 and saved registers already in use, else a new one from r31 down; r0 is never given
  to a value used as a load/store base or in `addi`. Consequences that were each confirmed by
  compiling:
  - With fewer than 29 neighbours everywhere, order is simply: newest temporary first, then
    named locals in declaration order, then arguments last-first.
  - A value with 29 or more neighbours survives the first sweep and is coloured before all the
    short-lived temporaries. Whether a variable has 28 or 29 neighbours can decide a whole
    function (`max` in `fn_801F20A8`).
  - A copy the allocator merges away stays in its neighbours' lists as a "ghost" and still
    counts toward the 29.
  - A parameter that is assigned to (`nest += ...`) is coloured last of its group; a late-declared
    local standing in for it only imitates that.
  - A sum written as one expression puts every partial sum in a fresh temporary; the same sum
    accumulated in a variable does not. They give different pixel registers.
- Fix: dump the allocator's own priority list for the draft, find the first value coloured in
  the wrong position, and change the source so its numbering or neighbour count changes.
  The script used for this (`mwccdump.py`, not in this repository) runs the real GC/1.3.2
  compiler under `gdb` and writes the virtual registers, interference graph, priority list and
  both scheduling passes (about half a second a run). Its addresses and data layouts were
  worked out from a public script that has no licence file, so it is not included.
- See: `src/hvqm4/fn_801F20A8.c`, `src/hvqm4/fn_801F29C8.c`.

## CodeWarrior: a `void*` parameter keeps an address in its own register; a chained assignment leaves a ghost copy (2026-12-12, first used on fn_801F20A8)
- Symptom: (1) the original keeps `&s->buf` in a register of its own; a draft folds it into
  displacements and is one instruction short (425 for 426), and until now only a one-trip
  `for (n = 0; n < 1; n++)` loop around the call fixed it. (2) Every instruction right, but a
  long-lived variable is one neighbour short of being coloured early (28 of the 29 it needs).
- Cause: (1) the frontend propagates `base + constant` into every use, but not through a
  pointer conversion. (2) `a = b->f = *p++;` emits load, store and a copy into `a`; when `a` has
  a second definition on another path the copy survives to colouring, is merged there, and the
  merged-away value stays in the neighbour lists.
- Fix: (1) give the innermost reader a `void*` parameter and convert inside:
  `static inline u32 getBit(void* p) { BitBuffer* s = p; ...`. (2) write the refill chained:
  `word = s->bits = *s->next++;` with `word = s->bits;` in the else arm. Checked on the landed
  file: a typed parameter gives 425 instructions, the unchained refill 428, `u8 shift` 425, and
  `min` declared before `max` 344 of 426 identical.
- Limits: `fn_801F12C8` and `fn_801F1028` still match with this `getBit`; `fn_801F0348` matches
  with `void*` alone (its one-trip loop can go) but not with both spellings together. The
  landed siblings were left as they are.
- See: `src/hvqm4/fn_801F20A8.c`.

## CodeWarrior: an instruction the peephole later removes still takes a scheduling slot (2026-12-12, first used on fn_801F29C8)
- Symptom: every instruction right, two volatile registers swapped (`row` r6 / `sy` r11, the
  original has r11 / r6), and the block's instruction order off by a few slots. No declaration
  order, statement order or temporary fixes it (about 150,000 variants had been tried).
- Cause: CodeWarrior schedules a block twice: once before register allocation (on virtual
  registers) and once after. The interference graph is built on the first pass's order, and the
  second pass only redoes blocks that changed. `(x & MASK) >> n` compiles to two `rlwinm`; the
  peephole merges them, but the first one stays in the block, dead, through the first scheduling
  pass and register allocation. That extra slot moves the `add` that last reads `nest` ahead of
  `slw sy`, so `sy` can take the register `nest` frees. The final code has no trace of the extra
  instruction. **This corrects point (3) of the entry below:** instructions are not only
  scheduled before registers are assigned; register choice and instruction order depend on
  each other through the two passes.
- Fix: write exactly one field per arm mask-first, `((bits & 0x7C0) >> 6)`, keep the others as
  `(bits >> n) & m`; statements in the reference decoder's order (pointer, x step, y step);
  declarations in the order the registers should be handed out (`sy, min, sx, max, row`). Zero
  mask-first fields gives 166 of 251 identical, two give 235 or 247. A second spelling also
  matches (a shared `t = (bits >> 11) & 3` used as `t & 1` and `t >> 1`), for the same reason.
  Which one Hudson wrote is unknown; both are matching aids.
- See: `src/hvqm4/fn_801F29C8.c`.

## CodeWarrior: keeping `&s->buf` in its own register, and a pointer read in an unrolled loop (2026-12-12, first used on fn_801F20A8 draft)
- Symptom: (1) the original keeps two registers for one stream, `r6 = state + idx*20` for the
  tree load (`lwz 0x60e8(r6)`) and `r7 = r6 + 0x60d8` for the bit fields, where a draft has one
  pointer (`dc`, tree at `16(rX)`) or folds everything into displacements off one base.
  (2) In a 4x4 output loop the original reads column 0 through a stepped pointer (`lwz 0(r5)`,
  `addi r5,r5,16`) and columns 1 to 3 as `result[(i+x)]` from a fresh base, where a draft
  indexes all four the same way.
- Cause: (1) CodeWarrior forward-substitutes `base + constant` into every use unless the value
  was hoisted out of a loop first. The hoist only happens when the loop also holds a widening
  of a narrow local (`s32 sh2 = shift;` with `u8 shift`). (2) Strength reduction never turns an
  `s32` array index into a stepped pointer; that only comes from an explicit pointer in source.
- Fix: (1) pass `&state->dcValues[planeIdx]` straight to the inline readers (with
  `BitBuffer* b = &s->buf;` inside `decodeHuff`) and wrap the first call in a one-pass loop
  that also copies the narrow local: `for (n = 0; n < 1; n++) { sym = decodeSOvfSym(...); sh2 = shift; }`.
  A matching aid, like the one-pass loop in `fn_801F0348`. (2) write column 0 as `*out` with
  `out += 4` per row and start the inner loop at `x = 1` with `result[i + x]`.
- See: `src/hvqm4/fn_801F20A8.c`.

## CodeWarrior: argument type match and explicit pointer steps set saved-register order (2026-12-12, first used on fn_801F3148)
- Symptom: every instruction right, but two callee-saved registers swapped (`state` r31 and
  `stride` r21, the original has them the other way round). Declaration order, scope and
  copies of the variable changed nothing.
- Cause: (1) a variable passed to a call where its type differs from the parameter's type
  (`s32` to `u32`, `int` to `long`) is ranked ahead of the others for r31 downward, and it
  drags the earlier arguments of that call up with it; with an exact type match it is ranked
  by declaration order. (2) Pointers the optimizer derives from `&a[i]` are ranked ahead of
  declared locals; pointers stepped explicitly (`m++, plane++`) follow declaration order.
  (3) CodeWarrior schedules instructions first and assigns registers afterwards, so
  declaration order never changes instruction order.
- Fix: declare the callee with the parameter types that put the conversions where the original
  has them (here `s32 planeIdx` for `fn_801F0B88` so `i` and `state` are plain copies, and
  `u32 stride` so `stride` converts), step loop pointers explicitly, then declare locals in
  register order (r31 first). A local prototype may differ from the callee's own definition.
- See: `src/hvqm4/fn_801F3148.c`.

## Large ProDG functions: frame, then shape, then store order (2026-12-04, fn_800B1524)

- **Frame.** List every `addi rN,r1,OFF` and `OFF(r1)` in the original. Function-scope
  objects are allocated first in declaration order. A struct passed by value gets a
  temporary slot; the next named local declared after it takes that slot if it fits; a
  slot that held a named local is not reused. If no scoping reproduces the offsets,
  declare the objects at function scope and copy explicitly.
- **Shape.** Diff with registers masked (`re.sub(r"\\b[rf]\\d+\\b", "R", insn)`). What
  is left is structure:
  - code for `default:` first means `default:` is written first;
  - `beq X; ble default` in a compare tree means `default` also has an explicit `case`
    one below X;
  - `lhz; rlwinm (clear one bit); sth` is `&= ~bit` on an `s16` field;
  - a field load before a compare that selects a constant is a `?:` inside the
    expression;
  - two identical calls left unmerged differ in prototype (a `double` against a `float`
    parameter keeps them apart).
- **Store order.** When only adjacent stores differ, permute the statements at each
  site and score with `tools/aligned_diff.py`. Sites are independent, so sweep them one
  at a time.
- Pointers that live in r3 in the original are block-local variables, one per block.

## CodeWarrior SDK files: recognise them, land them whole (2026-12-04, mix.c)

- Prologue `mflr r0; stw r0,4(r1); stwu r1,-N(r1)` is CodeWarrior. ProDG's is
  `stwu r1,-N(r1); mflr r0; ... stw r0,N+4(r1)`. Functions between the `ar` and `dsp`
  units are SDK audio code, whatever `rank_unmatched.py` calls them.
- One base register for several tables (`addi r31,rX,lbl@l` then `0x710(r31)`,
  `0xb8c(r31)`) means the tables are defined in that file. Dump them from the original
  with `strict_check.dol().read(addr, size)` and define them in declaration order.
- Frame much larger than the code needs, growing with the number of inlined calls: each
  inlined call reserves a slot the size of the callee's return type when the callee
  returns through a local. Change the return type and the local, not the callers.
- `mr rA,rB` against `addi rA,rB,0` for a call argument: index the array in every
  expression (`table[i].field`, `f(&table[i])`) and drop the local pointer.
- A chained assignment `a = b = c = 0` stores right to left; nine stores in descending
  address order are one chain.
- Drafting check: `cw_check.disassemble(path, "1.2.5n", ["-sdata", "8", "-sdata2", "8",
  "-i", "include/msl"])`, then compare `cw_check.instructions(listing, name)` with
  `decomp.original(fn)` for each function. The proof is the hash on a fresh link.

## Reloads of a small-data pointer: struct fields against casts (2026-12-04, fn_8019DCEC, fn_8019DA58)

- The original keeps `lbl_80338244` in a register across a word or float store and
  reloads it after a byte store. A store written `*(s32 *)((u8 *)M + 0x38) = v` forces
  the reload; a store to a named struct field (`M->file38 = v`) does not. Add the field.
- Two stores sharing one load of the pointer, byte store first in the assembly: write
  the float or word store first in the source.
- `stb rN` where rN holds the result of the `andis.` just branched on: the zero store is
  written inside both branches of the `if`; after the join the compiler loads a fresh 0.

## Rotated saved registers across two loops: one variable for both (2026-12-04, fn_801AA6A4)

- Two loops each with a block-local element pointer compiled to the right instructions
  with the saved registers rotated. One function-scope pointer assigned in both loops has
  twice the references, is allocated first and takes the register the original uses.
- `clrlwi rN,rN,24; xoris; stw; lfd; fsub` (signed conversion of a byte) is
  `s32 r = (u8)(...)`, then `(f32)r`. A `u8` variable is converted with the unsigned
  sequence.

## A constant converted to float at run time is an integer variable (2026-12-04, fn_801AABAC)

- `li rN,0; xoris; stw; lfd; fsub; frsp` for a zero, with no `0.0f` in the function's
  pool, means the source converts an integer *variable* that holds 0. A literal `(f32)0`
  is folded by the front end. cse then uses the converted register for every later
  `0.0f`, so write those as plain `0.0f`.
- A converted variable whose value already sits in a register as a float constant
  (`(f32)h` with `h = 0x1c0` next to a `448.0f`) leaves no conversion behind at all.
- If the zero sits in a saved register and the loop's first test uses it while the
  counter has its own `li`, the variable outlives the counter: declare it at function
  scope and set it again at its later use. Block-local copies end up in r0.
- `fneg; fdivs` where the operands are constants: the source reads an array element it
  has just stored (`-in[2].x / 6.0f`).

## Read the compiler's pass dumps when registers are wrong (2026-12-03, fn_801ACA14)

- `python3 tools/rtl_dump.py DIR/x.c -da` (an existing tool; copy the draft into a scratch
  directory as `x.c` first, the dumps land beside it). Cut one function out with
  `awk '/^;; Function fn_X/,0' DIR/x.i.PASS`.
- `.lreg`: "Register N used ... in block B" is block-local. A block-local value whose
  source dies in the instruction that sets it shares the source's register (in-place
  `mulli rK,rK,10`). If the draft computes into r0 instead, the source value is a variable
  that lives across blocks; make it a temporary.
- `.gcse`: "PRE: redundant insn ... reaching reg is R" is the compiler saving a value for
  a later recomputation. `addi rK,rK,1; mr rN,rK` ... `mr rK,rN` at a loop's ends is
  `for (...; i++)` plus `i + 1` used in the body. Hand-written saved copies get removed
  by gcse's copy propagation, or picked up by cse for the wrong use.
- `.gcse`: "Expression hash table (N buckets". N = (instructions / 2) | 1. The registers
  gcse creates are numbered in bucket order and spill slots follow register numbers, so a
  function that matches except for the stack offsets of spilled address registers is off
  in its instruction count before optimising. Two builds with different N give the hash
  (h mod N1, h mod N2), and from that the N the original needs.
- `.sched`: compare an instruction's place with the `.regmove` dump to see whether the
  scheduler moved it. It moves a copy or an increment above calls when the destination
  already lives across a call, and never when it does not.

## Register pins hide plain-source answers (2026-12-03, fn_801AC8E0, fn_801AB704, fn_801AB364)

- Symptom: a parked draft pins a register (`register ... asm("r29")`) to reproduce one
  instruction and is a few instructions off everywhere else.
- `lis rN,const@ha` above the first call with several `lfs const@l(rN)` after it: the same
  float literal used three times. Nothing to pin.
- Newly-pressed test, registers r9/r11 swapped in the two `lwzx`:
  `(pressed[n] ^ held[n]) & pressed[n] & mask` against `pressed[n] & ~held[n] & mask`. Both
  compile to `andc`; the allocation differs. Try both.
- `lwz rT,global; mr rS,rT` with reads through both: read through the global in each
  expression. A local pointer, in any statement order, removes the copy.
- `lis rN,sym; addi rN,rN,sym@l; lwz 0x60(rN)`: a local pointer to the object, then fields.
  `(u8 *)&sym + 0x60` folds the offset into the relocation.
- A constant that is set inside a loop and reloaded into r0 after it (instead of staying
  in a callee-saved register) means all 18 callee-saved registers are in use: one of the
  draft's variables should be shared with another.
- When hand variants stall on a few statements and the pass dumps do not settle it,
  enumerate them: `itertools.product` over
  the choices, one file per variant, `tools/aligned_diff.py FILE 0 | tail -1` for the
  count, sorted. 320 variants took about four minutes.

## GX FIFO writes go through the `GXWGFifo` symbol, not a constant address (2026-11-29, fn_801A411C)
- Symptom: a vertex-drawing loop matches except that a table load and a float conversion's
  stack store sit after the last two `sth rX,-0x8000(r31)` FIFO writes; in the original they
  are scheduled above them. Register numbers of the conversion temporaries swap with it.
- Cause: the scheduler (sched1) only moves a load above a store it can prove does not alias.
  A FIFO written through a constant address (`(volatile T *)0xCC008000`, or a struct at
  0xCC000000) has no base term, so it may alias the table; past 32 pending memory references
  the dependence is forced. A named symbol has a base: two different symbols never alias.
- Fix: declare the SDK's `extern volatile Pipe GXWGFifo[];` (unsized, so it is not small
  data) and write through `GXWGFifo[0]`, ideally via inline GXPosition3s16/GXColor4u8/
  GXTexCoord2s16; define `GXWGFifo = 0xCC008000;` in ldscript.tpl. The code bytes are the same
  (`lis 0xCC01` / `-0x8000`), only the schedule changes. Since 2026-12-03 the strict checker knows
  the address (`strict_check.ABSOLUTE`), so such functions land. `decomp.py check` prints the
  relocation differently from the original's `-0x8000` and under-reports them (87/124 for a
  full match): go by `strict_check.py`. Add the unit by hand.
- See: fn_801A411C in src/game/fn_801A256C.c and its twin in src/game/fn_8000C1A8.c.

## libm needs its own flags and `ProDG/3.8.1-libm` (2026-12-23; replaces the 2026-11-12 entry, which said no compiler here can match it)
- Symptom: fdlibm functions (0x801B40E4..0x801B7E38, 0x801F5620..0x801F673C) have the right shape but keep diverging:
  branchless `subfe/nand/andc/and/or` selects, float pools in `.sdata`, floating-point code in another order, two stack
  slots for the unions of two variables.
- Cause: the library was built with SN's compiler, but with GCC 2.95's stock settings where 3.8.1 (and every other build
  here) has SN's own: BRANCH_COST 3, not 0; 750 latencies of 3 for compares and FP operations and 4 for double
  multiplies, not 1, 1 and 2; 64-bit integers allowed in FP registers. No flag changes these.
- Fix: `mw_version="ProDG/3.8.1-libm"` and `extra_cflags=["-mstrict-align", "-fno-builtin", "-msafe-sda", "-G1024"]` on
  the Object() line, and plain newlib source (1.10 or older). `tools/prodg_libm.py` makes that compiler from 3.8.1;
  `tools/prodg_libm/libmcc.c` says what it changes. It is a reconstruction; SN's real build has not been found.
  - `-msafe-sda` puts the float pool in `.sdata`; `-mstrict-align` keeps `float y[2]` in memory; `-G1024` puts the tables in
    `.sdata2` (the largest is 792 bytes), but only arrays with an explicit size: `aT[11]`, not `aT[]`.
  - The library keeps every file's constants in `.sdata2` in declaration order, also those the code never reads. Leave
    none out. A label on the first one (`one __asm__("e_asin_one")`) gives symbols.txt a name to place them by.
- One matching aid is left: `(e0-3)/8` in `fn_801B7384` is spelled out, because the branch-free signed division that
  BRANCH_COST 3 gives is not restored.
- The older check still tells a library apart: count functions that have `subfe` and `nand` together. The game's have none.
- See: src/game/fn_801B698C.c, __ieee754_pow.c, sqrtf.c.

## Reproduce a `.sdata` literal pool with non-const statics in first-use order (2026-11-12, fn_801B5DF8)
- Not needed for libm any more (see the entry above): `-msafe-sda` gives this pool from plain constants.
- Symptom: the original loads folded `static const double` constants with `lfd f,sym@sda21(r0)`
  from `.sdata`, and the data order is the order of first use, not declaration order.
- Cause: the original compiler put its literal pool in `.sdata`; this toolchain puts pools in
  `.rodata` (`lis/lfd @l`) regardless of `-G`/`-msdata`, so const-folded constants never match.
- Fix: declare the constants `static double` (non-const) in first-use order; the loads become
  sda21 and `.sdata` lands at the original address. Write `copysign(huge,x) * huge`, not
  `huge * copysign(...)`, to keep the fmul operand order the folded constant would give.
- First used on what is now src/game/scalbn.c, which no longer needs it.

## libgcc2 objects: `-G256` extra_cflags and a sized `__clz_tab[256]` (2026-11-12, fn_801BC1A4)
- Symptom: `__divdi3/__moddi3/__udivdi3/__umoddi3` are 3 instructions long because the 256-byte
  `__clz_tab` is addressed `lis/addi` instead of `li r9,tab@sda21`; the original keeps one
  table per object in `.sdata2` (0x8033916C, 926C, 936C, 946C).
- Cause: the SN driver never defines `_ARCH_PPC`, so longlong.h uses the table fallback, and
  libgcc was built with a large small-data threshold. `-G` is forwarded to cc1, but an
  unsized `static const UQItype __clz_tab[] = {...}` never becomes small data; `[256]` does.
- Fix: `Object(..., extra_cflags=["-G256"])`, `__clz_tab[256]`, `static inline __udivmoddi4`
  in each unit (include/libgcc2_di.h, `#define LIBGCC2_NEED_UDIVMODDI4`). Keep the table out
  of units that do not use it or strict_check reports unreferenced `.rodata`.
- See: include/libgcc2_di.h.

## GCC 2.95 EABI `va_start` is a copy of the `__builtin_saveregs()` block (2026-11-12, fn_801B7E38)
- Symptom: printf/sprintf store a 12-byte `{gpr,fpr,overflow,save}` block, then copy it to a
  second slot and pass the copy's address to vfprintf.
- Cause: on SysV PowerPC, `__builtin_saveregs()` spills r3..r10 (f1..f8 under `bne cr1`), builds
  the va_list block in the frame and returns its address; va-ppc.h's va_start does
  `(AP)[0] = *(struct __va_list_tag *)__builtin_saveregs();`.
- Fix: include/newlib_stdarg.h. `__builtin_args_info(0)` is not usable here (it yields 0/33).
- See: src/game/printf.c, sprintf.c.

## `crclr cr1eq` before an indirect or direct call = unprototyped callee (2026-11-12, fn_801B803C)
- Symptom: `crclr cr1eq` (crxor 6,6,6) before `blrl`/`bl`.
- Cause: GCC 2.95 SysV clears CR bit 6 before calling a function with no prototype in scope
  (`int (*cmp)()` in qsort; `_vfiprintf_r` undeclared in stdio.h) to say "no FP varargs".
- Fix: declare the callee without a prototype (`int f();`). A prototyped call has no crclr.
- See: src/game/qsort.c, vfprintf.c (the dispatcher).

## `*p = x; p++;` instead of `*p++ = x` when p is a global char pointer (2026-11-12, fn_801B9294)
- Symptom: original reloads the global pointer after the byte store; `*g++ = x` CSEs the load
  and hoists `li rN,g@sda21` out of the loop, costing a callee-saved register.
- Cause: a `char` store may alias the pointer variable, so the second statement must reload it.
- Fix: write the store and the increment as two statements.
- See: src/game/fn_801B9294.c (SN stdio writer, 54/54).

## `decomp.py check` on drafts with comments (2026-11-12)
- Symptom: `hand_check.py` prints "doesn't compile" for a draft that compiles.
- Cause: its fast path feeds the source to cc1 as `.i`, and ProDG cc1 rejects `/* */` there.
- Fix: none needed since 2026-12-23: the fast path takes the comments out first.

## Fixture-driven verification of big walls (2026-11-11, fn_8016C734)
- Symptom: a multi-kilobyte state machine (48 states, 199 call sites) is too big to
  reconstruct by trial and error; every draft scores near zero.
- Cause: with no behavioral model, register/scheduling probes are shots in the dark.
- Fix: before writing C, run the original asm under Unicorn with thousands of
  synthetic cases (3,803 cases, 99.6% instruction coverage), stub calls, and capture
  argument bits/stack/object-graph snapshots. Reconstruct against that ground truth.
- See: tools/ppc_emulation.py. Note: enable MSR.FP in Unicorn or FP ops throw immediately.

## Shared `s32 zero` local for mixed-width zero stores (2026-11-08, fn_800BCFB8/fn_800BC05C; earlier form in fn_80036B1C)
- Symptom: original zeroes several fields (u16 + u32 mix) reusing ONE `li r0,0`;
  naive `= 0` per store emits multiple zero loads.
- Cause: each `0` literal is an independent value the scheduler may rematerialize.
- Fix: declare one `s32 zero = 0;` (or `register int zero asm("r0")`) and assign every
  field from it — one definition forces one register reused across all stores.
- See: fn_800BCFB8, fn_800BC05C, fn_80098A4C, fn_800600F4, fn_800E3064, fn_80036B1C.

## Store-order + empty-asm barrier permutation search (2026-11-08)
- Symptom: all instructions present, wrong order; scheduler reorders stores.
- Cause: ProDG's scheduler groups/hoists stores; C source order isn't the emit order.
- Fix: brute-force store orderings and empty-asm barriers (pins scheduling across a
  point) until the sequence matches; automate it.
- See: tools/permute_block.py, fn_800600F4, fn_800E3064 (winning sequences
  look like: 64,7F0,7E7,[barrier],260,7E8,[barrier],7EC).

## ProDG transposes rlwinm clear-mask bits by 13 (2026-11-07, fn_800568C0)
- Symptom: target has `rlwinm r0,r0,0,24,20` + `oris r0,r0,0x10`; writing the
  "correct" C `x & 0xFF1FFFFF | 0x100000` emits `rlwinm 11,7` instead.
- Cause: ProDG's mask convention shifts the cleared field by 13 bits vs. the literal.
- Fix: spell the mask so the EMITTED clear-region is the one you want: to clear bits
  21-23 write `& 0xFFFFF8FF` (clears 8-10 in C, 21-23 in machine code).
- See: fn_800568C0, fn_80074C10, fn_80098720, fn_800BC238.

## Last sth + last stfs are hoisted to the front (2026-11-07, fn_800568C0)
- Symptom: the final halfword store and final float store appear FIRST in the draft.
- Cause: ProDG schedules the last store of each kind before the rest of the block.
- Fix: write those two fields LAST in C source so the hoist lands them in the
  target's position.
- See: fn_800568C0 (FAC + 7CC written last; emitted 832,80,FAC,...7CC exactly).

## "Redundant unsigned lower-bound check" = emit_case_nodes switch shape
## (2026-11-08, fn_800A80E4)
- Symptom: target emits a redundant unsigned range test before a dispatch.
- Cause: GCC's emit_case_nodes for an UNSIGNED switch index whose root has a
  non-leaf right subtree.
- Fix: write `switch ((u32) x)` with `case 0: default:` — (u32) alone or case 0
  alone don't reproduce it; both together do.
- See: fn_800A80E4 (LANDED).

## Redundant `mr r3,r31` before a call = callee returns a value (2026-11-08,
## fn_80048200) or the r3-clobber aid (fn_80125D74)
- Symptom: original copies an argument into r3 right before a call "for no reason".
- Cause: the helper actually returns something (declare it s32), or the target keeps
  r3 live across the call (r3-clobber matching aid).
- Fix: fix the prototype first; if the redundant mr persists, use the r3-clobber aid.
- See: fn_80048200 (LANDED), fn_80125D74 (LANDED).

## Exact float literals matter in pools (2026-11-08, fn_8004093C)
- Symptom: literal-pool bytes differ by one constant.
- Cause: e.g. 0x3FCCCCCC is 1.5999999f, NOT 1.6f; pool entries are byte-exact.
- Fix: compare pool words against the exact bit patterns before assuming the decimal.
- See: fn_8004093C (LANDED).

## Hoisting a pointer sub-expression to a block-top local (2026-11-08,
## fn_8006A240)
- Symptom: target hoists `addi r7,r3,0x5E8` early; inline `e + 0x5E8` folds elsewhere.
- Cause: the combine pass can't fold a base+offset across basic blocks.
- Fix: assign `sub = arg0 + 0x5E8;` at the top of the function, even if only the
  final test uses it.
- See: fn_8006A240 (LANDED).

## Bound r0 load-temp + "+r" barrier to force a two-register mask (2026-11-12, fn_801721E4)
- Symptom: target has `lwz r0,off(base)` + `andis. r29,r0,mask`; draft coalesces to
  `lwz r29,off(base)` + `andis. r29,r29,mask`.
- Cause: ProDG coalesces the load destination with the long-lived masked result unless
  the loaded value is forced into a different register.
- Fix: `register u32 flags asm("r0");` for the loaded value and `register s32 v asm("r29")`
  for the mask result (two-step assignment). If a later call then reuses the proven-zero
  value (`mr r6,r29` instead of `li r6,0`), add `__asm__ volatile("" : "+r"(v));` in that
  branch to hide its value without moving it out of the register.
- See: fn_801721E4 (LANDED 2026-11-12).

## 2026-11-25 — distinguish clrlwi/clrrwi with flag basis fixtures
- Symptom: full controller fixture passes but states14/20 clear the wrong flag.
- Cause: clrlwi ...,1 clears bit31; clrrwi ...,1 clears bit0. Zeroed fixtures hide both.
- Fix: use assembly-derived masks and exercise every single-bit basis/complement; 5148-case audit exposes 140 failures, all fixed.

## C734: types and ignored return values resolve the final instruction differences

- An arbitrary `s16 (*)[N][2]` cast over an s32 backing table can warn under native GCC and alter ProDG alias analysis. An explicit union with word and signed-short-array members both documents the table and recovers original register lifetimes/indexed-load operand order. All three volley tables improved; simple addition reversal, pointer scopes and register forcing did not.
- After all literal pools and registers match, apparently arbitrary call-setup swaps can mean the prototype has the wrong return type. C734 had19 differing words left; correcting 710E8/B1444 to non-void, AB50 to void and A42C4 to the other callers' ignored integer-return convention removes all 19. A 720-variant store permutation search had failed to fix the same schedule. Check callee return instructions and other matching callers before further permutations.
- Standalone pool alignment can hide the correct translation-unit boundary. Grouping C688/C6C4/C6FC with C734 recovers the entire 764-byte pool. A named zero at the driver's padded boundary is used by F14C and must remain exported in `.rodata`.
- wibo SIGSYS here came from the syscall sandbox, not a damaged compiler. Do not change compiler/checker flags to compensate for a sandbox failure.
- See: `src/game/fn_8016C688.c`. No runtime character/scene identity was inferred.

## SDK files with hand-written assembly inside (2026-12-04, AXFX chorus and reverbs)

- Signs that a CodeWarrior SDK function was assembly in the source: `stmw`/`lmw`, `mcrxr`,
  `bne+` hints, paired-single instructions, compares into cr7, FPRs f14 and up saved by
  hand, and `.sdata2` constants reached with `lis`/`@l` instead of through r2. Write it as
  `static asm void f(...) { nofralloc ... }` generated from the listing; the C functions
  around it are ordinary.
- Its float constants cannot be literals, so the source names them (`static const f32
  value0_3 = 0.3f;`). They are emitted where they are defined, after the literals of the C
  functions above them. That order in `.sdata2` shows where the definitions go.
- A second int-to-float magic double (0x4330000080000000) in `.sdata2` marks the start
  of the next file's constants.
- Two pairs of doubles 0.5, 3.0 that nothing references are `math.h`'s `sqrt` inlines'
  constants in a file that includes it without calling them.
- A wrapper that returns a callee's result after restoring interrupts: if the result
  takes the argument's register in the original, declare the result variable first
  (`BOOL ret; BOOL old = OSDisableInterrupts();`).

## CodeWarrior 1.2.5: same instructions, parameter and loop counter in the wrong END of the
## saved registers (2026-12-04, AXFX ReverbHICreate)

- Symptom: every instruction right; the first parameter and an outer loop counter sit in
  the lowest saved registers (r20, r21) where the original has r30, r31, or the reverse.
  Everything else keeps its order and shifts by two.
- Cause: the function is at this compiler's limit of 29 neighbours per integer value.
  Values with 29 or more neighbours are coloured first and take r31 downward; the first
  parameter (internal number 32) and the last-declared named local are the ones that get
  stuck.
- Fix: add (or remove) one local that only carries a value into a call argument, inside
  the loop: `p = dl->inputs; memset(p, 0, n);` instead of `memset(dl->inputs, 0, n);`.
  It is merged into the argument register and emits nothing, but counts as one more
  neighbour for every value alive there. If the helper is inlined several times, every
  copy adds one.
- Then, and only then, declaration order matters: the local declared last is the one
  that joins the parameter at the top.
- What does nothing: declaration order while nothing is stuck, loop forms, `inline`,
  `register`, integer type names, compiler version, flags, optimiser pragmas.
- Sources for the rule: the public reconstructions `doldecomp/mweppc` and
  `JackPriceBurns/mwcc` (the second is about 1.2.5 itself and lists more levers).
- Unused `static const` data is dropped even under `#pragma force_active on`; make it a
  global with a name of its own.

## CodeWarrior 1.2.5 SDK code: four small spellings (2026-12-04, AX)

- Frame 8 bytes too big, instructions otherwise right: move the locals of a late block
  (a copy loop's pointers and counter) into that block.
- A local pointer is computed into the argument register and then copied to a saved one,
  one instruction more than the original: keep the local for the test but pass the call
  the expression again (`f(&table[p->index])`). The original then has the local in the
  saved register and a plain move before the call.
- A global's address is loaded later than in the original inside an inlined helper:
  look for a value the source computed twice (`frames = *sum / 160; if (frames) { delta =
  *sum / 160;`).
- Several globals each incremented and reduced (`x += 1; x %= 3;`): the stores are
  regrouped, so the listing shows all the increments and then all the remainders. Write
  them per variable.
- `s16` structure fields copied with unsigned loads were copied through a `u16*`.

## SDK libraries: dropped functions, kept constants, and inlining (2026-12-04, SYN/SEQ)

- The original linker dropped library functions the game never calls but kept every
  constant of the object. A file's `.sdata2` can therefore end with constants no code in
  the binary uses. Our link drops unreferenced constants: define them as named globals
  under `#pragma force_active on` at the end of the file. Leave the dropped functions out
  of the source; nothing can check them.
- A static function is called in the original but inlined by your build, same source
  otherwise: put `if (0) { OSReport(NULL); }` where the debug library has its assertion.
  It emits no code and no data and stops the inlining. Seen in `__SYNSetData` and
  `__SEQRunEvent`. Defining the function after its caller also stops it but moves it in
  the file.
- An undeclared float function (`powf`) shows as doubles loaded for the arguments and an
  integer-to-float conversion after the call. Declare it.
- A function the original contains but nothing references (AXART's `AXARTAddSound`) is
  dropped by our link and shrinks the DOL: put it under `#pragma force_active on`. To
  check that nothing references it, scan the DOL for a `bl` to it and for a data word
  holding its address.
- A dropped function's constant in the MIDDLE of a file's pool: define the named global
  between the two functions whose constants surround it.

## SDK files linked only in part, and constant pools laid out by dropped functions
## (2026-12-05, CARD / DVD / MTX)

- List the functions no split covers by ADDRESS RANGE against `splits.txt`. Names mislead
  both ways: a named function can be unmatched, and an `fn_` one can sit inside a linked
  file.
- If another project has decompiled the same SDK build and its licence allows it, try the file as it stands with this project's
  include lines. Undefined debug macros (`ASSERTMSG`) compile as function calls: remove
  those lines.
- Constant-pool order wrong because an earlier, dropped function introduced the shared
  constants first: write that function in front of the live ones. Our link drops it and
  the shared constants keep their place. Do NOT replace live literals by named constants:
  a plain one is folded back into a literal, and one wrapped in a structure is loaded
  like a variable, which changes register allocation.
- Constants only a dropped function used stay as named globals at the right spot.
- Which calls stay calls tells you the helper structure. If the original calls X once and
  also has a copy of X inlined in the same function, the called one sat inside a static
  helper that was itself inlined. An inlined helper that returns a value leaves a stack
  slot of that size, which shows as later locals 4 bytes further up (OSFont's `ReadFont`).
- An `inline` function has no stand-alone copy in the object. If the original has one
  (and its jump table in `.data`), make it an ordinary function; callers still inline it.
- A per-file section alignment override in `configure.py` that was needed for a partial
  split is wrong once the whole object is linked: data lands a few bytes early.
