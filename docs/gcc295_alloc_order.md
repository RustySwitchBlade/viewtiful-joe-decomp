# GCC 2.95 (ProDG) register allocation order

Source of truth: `gcc/config/rs6000/rs6000.h` from GCC 2.95.3
(the ProDG compiler is GCC 2.95.3-based; verify against the SN GPL source release when
it is staged). This is the order the allocator hands out registers; the first free
register in the list goes to the pseudo being processed. **Read the allocation order
before the register — pins are symptoms.**

## The order, decoded

```
GPRs:  r0,  r9,  r11, r10, r8,  r7,  r6,  r5,  r4,  r3,
       r31, r30, r29, r28, r27, r26, r25, r24, r23, r22, r21, r20, r19,
       r18, r17, r16, r15, r14, r13, r12
FPRs:  f0,  f13, f12, f11, f10, f9,  f8,  f7,  f6,  f5,  f4,  f3,  f2,  f1,
       f31, f30, f29, f28, f27, f26, f25, f24, f23, f22, f21, f20, f19,
       f18, f17, f16, f15, f14
CRs:   cr7, cr6, cr1, cr0, cr4, cr3, cr2
       (plus cr5, mq/xer near the very end)
```

## Practical consequences

- The **first GPR pseudo** the allocator processes lands in **r9**, the second in
  **r11**, then r10, r8, r7, r6, r5, r4, r3, and only then the callee-saved r31 down.
  Most of this project's near-miss register rotations (`r9` vs `r11`, `r10` vs `r8`)
  are the allocator processing two pseudos in a different order, which is decided by
  pseudo creation order (statement order) and live-length priority — not by
  declaration order alone.
- The **first float pseudo** gets **f0**, then **f13, f12, f11, f10, f9, f8, ...**.
  The recurring f12/f13 swaps mean two float pseudos were processed in the opposite
  order; a swap is fixed by making the wrong one be created later (or die earlier),
  not by renaming.
- Callee-saved registers (r31 down to r12, f31 down to f14) are only reached after
  the volatile set — so a value that survives a call ends up in r31/r30/... only when
  the function has many live values, matching the observed "keeps lis r27 across
  calls" patterns in large functions.
- `r0` is allocatable and comes before r9 — but many pseudos can't use r0 (it cannot
  be a base for load/store addressing on PPC), so the allocator skips it for those,
  which is why short-lived values often land in r0 while address-capable values start
  at r9.

## Worked examples

- `fn_8009F8A4`: the original's `game` (r11), `i` (r10), `kind` (r7) exactly match
  the second/third/sixth slots of the GPR order (r0 was consumed by the count temp).
  Writing `lbl_803381B0` inline (no `game` local) changed pseudo creation order just
  enough to reproduce it.
- `fn_80045EC4` (matched 2026-11-05): direct scalar stores grouped by the four
  vectors at A18, A5C, AA0 and AE4, followed by value2E8 and flags178, produce the
  target's six constant registers and complete schedule. Named float locals and
  bindings regressed. The earlier claim that store ordering could not solve this
  function was wrong: grouping also changes constant pseudo creation and uses.

## Open questions

- The exact processing order (local-alloc's priority vs pseudo number) is still
  inferred from results; a probe with two/three deliberately long-lived pseudos can
  pin it. See `docs/prodg_toolchain.md` for the compile probes.

## The processing order (local-alloc, GCC 2.95.3 `local-alloc.c`)

Pseudos ("quantities") are allocated in DECREASING order of

```
QTY_CMP_PRI = floor_log2(n_refs) * n_refs * size / (death - birth)
```

with ties broken by ascending pseudo number (creation order). So: more references
and shorter lifetimes are processed first, and each takes the first free register in
the order above. Multi-basic-block values go through global-alloc, whose allocno
ordering differs; treat the formula as a model to test against, not as a complete prediction.
`fn_80045EC4` is now matched by grouped scalar initialization (see above).

Practical levers this gives, beyond reordering statements:

- **More references = earlier register.** Reusing one constant/pointer more times
  pushes it toward f0/r9; splitting a use into a separate variable demotes it.
- **Shorter lifetime = earlier register.** A value born late and dying early beats a
  long-lived one of equal reference count; this is why "compute it right before the
  use" sometimes rotates registers when nothing else changes.
- **Equal priority = creation order.** Two symmetric single-use values keep source
  statement order in the allocation; swap their first uses to swap registers.

## Explicit float bindings

ProDG spells float register names `fr0` through `fr31` in local register
bindings, not `f0` through `f31`. A bound input can become the destination of
its final use; if that coalescing changes the target, give the result a separate
binding too. `fn_8004B654` matched with height/range in `fr12`/`fr11` and the
second comparison sum in `fr0` (2026-11-05).
