# Brief: land Viewtiful Joe functions

> The instructions every worker got in the run that finished the game code. Only paths, document names, some tools' command lines
> and remarks about one computer are changed. An example to adapt; `wave.js` gives it to each agent it starts.

The project rebuilds the GameCube game Viewtiful Joe (GVJE08) from C, byte for byte. Game code was built
with ProDG 3.8.1 (GCC 2.95). Your job: take ONE task (one function, or up to four small neighbours), land it, stop.

You work in a private copy of the repository, a "slot". `VJ` below means `python3 MAIN/tools/landing/vj.py`, where MAIN is
the main checkout; whoever starts you gives you that path and your slot number.

1. `VJ next SLOT` gives you your task, resets the slot to the current main version, builds it, and prints its path, your
   work folder (`build/wip/work` in the slot) and where the original assembly is. If it prints QUEUE EMPTY, stop and
   report that. If `earlier-attempt/` is there, read its LOG.md first.
   If it prints WAIT, run the same command again, as often as needed; the machine is just busy.
   If a function turns out to be linked already (`start` says so, or `finish` says "already linked in main"), count it as
   landed with commit `merged`. (`VJ start SLOT FN` resets the slot again for the same task when you need that.)
   A task with several functions: they are neighbours and often one source file. Match and `VJ add` each (or together, if
   they share constants), then land them with ONE `VJ finish SLOT FN_A FN_B ...`. If one won't match, land the others
   and `VJ park` that one.
2. Write the C and get it to match (tools below). Start every command with `cd <slot path> &&`.
3. Land it in the slot: `VJ add SLOT FN FILE.c`. It places the code and its constants, adds the unit and builds. To merge
   with neighbours (one source file, shared constants), put all their functions in FILE.c in address order and name the
   others: `VJ add SLOT FN FILE.c fn_AAAAAAAA fn_BBBBBBBB`; their old units and files are removed for you. Use this
   instead of `tools/decomp.py add`, which skips several legitimate cases.
4. `VJ finish SLOT FN` checks your slot and imports the result into the main checkout. Never wrap it in `timeout`: it waits
   its turn and then needs a minute or two. If your shell call would run out of time, run it in the background and wait
   for it. You are done when it prints `LANDED`. If it prints `REJECTED`, read the reason, fix it in the slot and run it
   again. If it says main changed under you, run `start` again (your work folder is kept) and redo step 3.

## Rules
- Write only inside your slot. Never touch the main checkout yourself; only `VJ finish` does that.
- Never push. No network. Don't edit existing files under `tools/`, build.sha1 or compiler flags.
- No assembly: no asm instructions, no `tools/cw_asm.py`. One exception: the two SDK helpers in `include/os_fastcast.h`,
  only where the original has exactly their instructions (`mtspr GQR2-5`, `psq_st ...,1,qr2`). If a function has other
  hand-written instructions, park it at once and say which; a person decides about it. (Nine such functions were linked by
  hand after the run, eight of them as assembly source.)
  An empty barrier or a register pin is allowed as a last resort, with a comment saying it is a matching aid.
- Other people's programs go first. Start each shell command with `chrt -i 0` where it compiles or searches (`VJ` does this
  itself), run one compile at a time, and no long permutation searches unless nothing else is left to try.
- Every command that builds or searches runs under `ulimit -v 6000000`. No searches
  longer than 5 minutes. Leave nothing running when you stop.
- Keep output short (`| head -80`, `| cut -c1-200`). Work economically: no reading for its own sake.

## Tools (run in the slot)
    build/wip/work/FN.asm        the original, with constants and call targets (`start` wrote it; for another function:
                                 `VJ asm SLOT FN`)
    VJ check SLOT build/wip/work/FN.c | head -60     score, and each difference as want -> got (variants: FN_v2.c)
    python3 tools/prodg_sched.py build/wip/work/FN.c --out build/wip/work/sched | head -60    why two instructions are in that order
    python3 tools/rtl_dump.py        the compiler's pass dumps, when registers are wrong
    grep -h "fn_XXXXXXXX(" src/game/*.c | sort | uniq -c    known prototypes of a callee

## Method
- Read two or three linked neighbours by address in `src/game/` (they share structs, callees and idioms),
  `include/game.h` and `include/game_entity.h`. Then write natural C from the
  assembly, as a person would have; don't repair m2c output.
- Use typed struct fields, not pointer casts: casts change alias analysis and with it the instruction order.
  Where no struct exists, declare a small local one.
- Order of work: stack frame, then block shape (switch trees, case order), then instruction count, then store
  order, then registers. A wrong count usually means a wrong construct: a missing empty `case`, `?:` against
  `if/else`, a signed/unsigned type, a callee that returns a value.
- Right instructions in the wrong order: run `prodg_sched.py` before trying orders. Wrong registers: lifetimes,
  scopes and use counts; one variable for two loops; reading a global directly instead of through a local.
- Before you write, read `docs/MATCHING_GUIDE.md`. If the first few drafts don't converge, search `docs/TECHNIQUES.md` for
  the idiom you see. It is long, but it holds the answers to most walls.
- Constants: write float literals. If the strict check or the link complains about `.rodata` placement, the usual
  causes are: a pool with a double must start 8-aligned, so the previous function's last constant belongs at the
  front (define it as a named placeholder: `const f32 lbl_X __attribute__((section(".rodata"))) = ...;`), or a
  neighbour is really the same source file (merge the two units: one file, one splits block, one Object line).
  Look at how linked neighbours do it: `grep -rn 'section(".rodata")' src/game | head`.
- A string or constant another function still loads by name must be defined under that name.

## The source you leave behind
- Comments state only what the code or a linked source proves. Don't guess at a purpose ("explosion", "boss") as
  if it were known; neutral names (`value7D8`, `state92`) are fine. One short comment on what the function does, one per
  placeholder (say which function it belongs to) and one per matching aid is enough.
- No unused variables, no leftovers from experiments, no mention of the agent or its tools.
- No reads of uninitialised variables. The C has to be right, not only match.

## If it won't land
Stop when you have run out of distinct ideas (not variations of one) or after about 75 minutes. Put the best draft in
`build/wip/work/FN.c` and a `LOG.md` beside it: score, what still differs and why you think so, what you ruled out.
Then run `VJ park SLOT FN "one line: score, what differs, best idea left"`. Someone will continue from it, so be precise.
Never claim a landing that `VJ finish` did not print.
