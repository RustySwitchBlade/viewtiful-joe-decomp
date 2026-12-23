# Tools, by task

What each tool does, one example, and whether you can use it for another game. How the tools fit together is in
[METHODOLOGY.md](METHODOLOGY.md); the matching tricks are in [MATCHING_GUIDE.md](MATCHING_GUIDE.md).

1. [Before you start](#1-before-you-start)
2. [Build and verify](#2-build-and-verify)
3. [Write a function](#3-write-a-function)
4. [Find out why it differs](#4-find-out-why-it-differs)
5. [Let a program search](#5-let-a-program-search)
6. [Land one safely](#6-land-one-safely)
7. [Run many agents](#7-run-many-agents)
8. [Judge a result from outside](#8-judge-a-result-from-outside)
9. [The codec, or any CodeWarrior code](#9-the-codec-or-any-codewarrior-code)
10. [Compilers, linking and data](#10-compilers-linking-and-data)
11. [Known faults](#11-known-faults)
12. [Use them for another game](#12-use-them-for-another-game)

## 1. Before you start

- **Build first** ([README](../README.md#building)). Nearly every tool reads `build/GVJE08/` and `orig/GVJE08/sys/main.dol`.
- **Run everything from the repository root,** after `ulimit -v 6000000`, which limits each process started from that shell to
  about 6 GB of address space. A bad address range can make a tool ask for all your memory.
- **Linux only.** Some tools need `/dev/shm`, `/proc` or `flock`. They were tested with Python 3.13 and use only its standard
  library, except in section 9's emulator tools. By their code they need Python 3.9 or later; older versions weren't tried.
- **The examples were run on 23 December 2026.** Those marked **(copy)** change files, or need a function that isn't finished.
  Run them in a copy of the project folder, with its `build/` and `orig/`. For the ones that need an unfinished function, first
  run `python3 tools/landing/unlink.py FN` and `ninja` in the copy.
- **`--help` prints the usage** of nearly every tool. The exceptions are the `test_*` files, `probe.py` and the three that the
  build runs itself (`prodg_sda_fixup.py`, `patch_object.py`, `prodg_libm.py`).
- **"Other games?"** in the tables assumes that you have set `tools/game.py` for your game (section 12).

You have to install these yourself:

| What | For | How |
|---|---|---|
| [m2c](https://github.com/matt-kempster/m2c) | `decomp.py draft`, `autogen_game.py`, `match_search.py` | `git clone https://github.com/matt-kempster/m2c build/tools/m2c` |
| [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) | `permuter_harvest.py` | [prodg_matching_guide.md](prodg_matching_guide.md), section 4a |
| A C preprocessor named `cpp` | `hand_check.py`, `aligned_diff.py`, `permute_block.py`, `decomp.py draft`, `prodg_sched.py`, `rtl_dump.py`, `match_search.py`, `autogen_game.py` | Debian and Ubuntu: package `cpp`, or `gcc` |
| Unicorn and a PowerPC GCC | the emulator tools | [hvqm4_video.md](hvqm4_video.md) |

### Try them on a finished function

Every function here is finished, and the matching tools accept finished functions. Copy one, change something, and compare:

```sh
mkdir -p /tmp/try && cp src/game/fn_80152220.c /tmp/try/
python3 tools/hand_check.py /tmp/try/fn_80152220.c
# an unchanged copy: fn_80152220 MATCH 388 B; strict ok
```

Only the lists of unfinished work are empty: `match_search.py` without `--only`, `autogen_game.py`, `twin_families.py` without a
function, `rank_unmatched.py` and `landing/remaining.py`. To give them something, take functions out of a copy with
`landing/unlink.py`. [tools/landing/README.md](../tools/landing/README.md) has a worked example.

### Names of draft files

Many tools take the function from the file name: `fn_80152220.c`, `fn_80152220_v2.c` and so on all mean `fn_80152220`. If a
function is in a file named after another one, use `python3 tools/decomp.py check FN FILE.c`.

## 2. Build and verify

After any change:

```sh
ninja                                   # build/GVJE08/main.dol: OK (only the progress table if nothing changed)
python3 tools/audit_units.py            # no problems (0 warning(s))
python3 tools/strict_check.py --linked  # 4651 functions checked, 0 failed
```

**`gate.py`** does it all in one go: configure, build, hash, unit audit, strict check. It stops at the first failure and commits
nothing.

```sh
python3 tools/gate.py          # or: python3 tools/gate.py OTHER_CHECKOUT
```

**`strict_check.py`** compares compiled functions with the original without linking: every instruction word, call
target, branch destination, global and constant, and the address where the function's constants would have to lie. A plain
comparison of disassembly leaves those out and reports matches that aren't.

```sh
python3 tools/strict_check.py fn_800E906C src/game/fn_800E906C.c
# fn_800E906C: MATCH, including targets and constants
```

It covers ProDG code, not the SDK or the codec. *Other games:* yes, the most useful one to take. Replace its `ABSOLUTE` table of
hardware addresses. It compiles through `decomp.py`, so a game built with another compiler needs a new compile step there.

**`test_strict_check.py`** tests the checker. It breaks correct sources on purpose (wrong call target, global, constant, or a statement
moved into an `if`) and counts the mistakes that slip through. The number takes every 200th unit; without it, all are tested.

```sh
python3 tools/test_strict_check.py 200     # 22 of 22 mistakes caught, in 19 units
```

A full run on 23 December caught all 5,128 planted mistakes in 3,869 units. *Other games:* yes, if functions and data are named
`fn_` and `lbl_` plus an address.

| Tool | What it does | Example | Other games? |
|---|---|---|---|
| `audit_units.py` | Finds sources that nobody configured, and configured units without a source or an address range | above | Yes |
| `dol_diff.py` | Lists the address ranges where your `main.dol` differs. No output means equal | `python3 tools/dol_diff.py` | Yes |
| `update_status.py` | Writes the progress tables in `README.md` and `docs/status.md` from the build report. `--check` only compares | `python3 tools/update_status.py --check` | After changes: the codec's totals and the three categories are written into it |
| `checkpoint.py` | The checks of `gate.py`, three of the tests below, and the progress tables. `--commit` also commits the tables | `python3 tools/checkpoint.py` **(copy)** | After replacing the tests |
| `test_strict_check_absolute.py`, `test_strict_check_data_addresses.py`, `test_strict_check_overlap.py`, `test_compile_time_limit.py` | Smaller tests of the checker | `python3 tools/test_strict_check_absolute.py` | No, they name functions of this game. The idea carries over |

## 3. Write a function

1. **Read the original.** Address columns are removed, and what is left is enough to write C from.

   ```sh
   python3 tools/show_asm.py fn_80152220
   ```

2. **Look at solved neighbours** in `src/game/`. They share structs, prototypes and habits. This helps more than a decompiler.
3. **Get a rough draft from m2c** if you want one. Rewrite it as natural C; don't repair it.

   ```sh
   python3 tools/decomp.py draft fn_800E906C
   ```

4. **Compile and compare.**

   ```sh
   python3 tools/decomp.py check fn_800E906C src/game/fn_800E906C.c
   # both instruction lists side by side, then: fn_800E906C: MATCH
   ```

| Tool | What it does | Example | Other games? |
|---|---|---|---|
| `decomp.py` | `draft`, `check`, and `add` (section 6) | above | After changing the flags and `CONTEXT_HEADERS` |
| `show_asm.py` | The original assembly without address columns. `--next LO HI MIN MAX COUNT` prints the next unfinished functions in a range | above | Yes |
| `compact_asm.py` | The same, with float constants shown as values | `python3 tools/compact_asm.py fn_80152220` | Yes |
| `pool_dump.py` | Prints the constants in a `.rodata` range | `python3 tools/pool_dump.py 8020A354 8020A3A0` | Yes |
| `twin.py` | Adapts a solved source to a function of the same shape: swaps symbols, numbers and floats | `python3 tools/twin.py src/game/fn_801599D0.c fn_801599D0 fn_8015988C /tmp/fn_8015988C.c` | Yes |
| `twin_families.py` | With a function: lists all functions of the same shape. With a number: groups of unfinished functions, largest gain first | `python3 tools/twin_families.py fn_801599D0` | Yes |
| `rank_unmatched.py` | Sorts unfinished functions by a rough guess at difficulty | `python3 tools/rank_unmatched.py --limit 20` **(copy)** | Yes |
| `duplicates.py` | Finds unfinished functions that are identical to a finished one | `python3 tools/duplicates.py --game` **(copy)** | Yes |
| `decompctx.py` | Puts a file's headers into one `ctx.c`, for [decomp.me](https://decomp.me) | `python3 tools/decompctx.py src/game/task.c -I include` | Yes, it comes from dtk-template |

`twin.py` misses numbers that the source writes in another form, so check its result with `decomp.py check`.

## 4. Find out why it differs

**`hand_check.py`** is the one to use in a loop. It prints a score and each difference as `original -> yours`, which is easy to
read the wrong way round. The score runs from 0 to 1 and measures how alike the two instruction lists are; 70% of it counts
registers and 30% ignores them. It is not the share of correct bytes.

```sh
python3 tools/hand_check.py /tmp/try/fn_80152220.c
```

With the two statements that set `flagsA78` and `other->flags7A8` swapped, the score is 0.947 and the output names the two groups
of instructions that changed places. **`aligned_diff.py`** shows the same with the lines around it, but compares instructions only:

```sh
python3 tools/aligned_diff.py /tmp/try/fn_80152220.c 3
```

**`prodg_sched.py`** explains the *order* of instructions. It runs the compiler with its own debug output and says which scheduling
rule put one instruction before another. Use it when the instructions are right and only their order is wrong.

```sh
python3 tools/prodg_sched.py src/game/fn_80152220.c --out /tmp/sched           # differences from the original, and why
python3 tools/prodg_sched.py src/game/fn_80152220.c --out /tmp/sched --list    # every instruction with its number
python3 tools/prodg_sched.py --selftest 20                                     # check the tool's rules against the compiler
```

`--why A B` explains one pair; the numbers are those in the list's `insn` column, for example `--why 213 20`. It does not explain moves between blocks. If the instructions
themselves differ, it says so and tells you to fix those first.

**`rtl_dump.py`** writes a dump after every pass of the compiler, for questions about registers. The files are large and land beside the
source, so copy the draft first:

```sh
mkdir -p /tmp/x && cp src/game/fn_800E906C.c /tmp/x/x.c
python3 tools/rtl_dump.py /tmp/x/x.c -da      # x.i.lreg and x.i.greg: registers; x.i.sched, x.i.sched2: order
```

| Tool | Other games? |
|---|---|
| `hand_check.py`, `aligned_diff.py` | Yes, once `decomp.py` is set up |
| `prodg_sched.py`, `rtl_dump.py` | Any game built with ProDG 3.8.1. The rules are those of GCC 2.95 |

## 5. Let a program search

Search finishes drafts that are nearly right. It rarely solves what you don't understand, and **it can find C that gives the
right bytes and is wrong.** Read every result.

**`permute_block.py`** tries every order of a few statements. Put `/*P{*/` on the line before them and `/*}P*/` on the line after,
with one statement per line and seven at most. `J` is the number of parallel jobs.

```sh
J=2 python3 tools/permute_block.py /tmp/try/fn_80152220.c P
```

**`match_search.py`** tries small edits: types, casts, statement order, loops, prototypes, register bindings. The strict check
decides. It writes matches to `build/wip/auto/`.

```sh
python3 tools/match_search.py 100 --only fn_800E906C --workers 1 --seconds 60
```

It matches this function after 23 compiles, and the result shows the problem. It declares `sqrtf` and the function as `void`,
although the function returns the result of `sqrtf`, and it binds three registers. The real source is one line.

**`autogen_game.py`** solves small functions without a person, from templates and cleaned-up m2c output:

```sh
# (copy) after: python3 tools/landing/unlink.py fn_800E1660 fn_800E2288 fn_800E2A84
python3 tools/autogen_game.py gen 64 800E0000 800F0000      # (copy) candidates up to 64 bytes in a range: matched 3
python3 tools/autogen_game.py family                        # (copy) reuse solved sources for the same shape
```

It landed about 2,000 functions here, but was of little use above 128 bytes. Its output has raw offsets instead of names.

**`permuter_harvest.py`** recompiles the best results of a decomp-permuter run and counts the instructions that really match,
because the permuter's own score can prefer a worse one:

```sh
python3 tools/permuter_harvest.py fn_80152220 PERMUTER_FOLDER --top 12
```

| Tool | Other games? |
|---|---|
| `permute_block.py`, `permuter_harvest.py` | Yes, through `decomp.py` |
| `match_search.py` | ProDG games, after replacing a list of this game's fields. Needs `autogen_game.py` |
| `autogen_game.py` | The frame, yes. Its rules name this game's globals, structs and functions, and have to be rewritten |

## 6. Land one safely

"Landing" a function means that the build links it from source. It takes a source file, an address range in `splits.txt` and
a line in `configure.py`.

The first three tools below build, compare the hash, and put the configuration files back if it is wrong. **They commit to git
only with `--commit`,** and then refuse to start if the configuration files have uncommitted changes. The last one never commits.

| Tool | What it does | Example | Other games? |
|---|---|---|---|
| `decomp.py add` | Gives a game function its own file and unit, then calls `promote_unit.py` | `python3 tools/decomp.py add fn_80152220 FILE.c` **(copy)** | As `decomp.py` |
| `promote_unit.py` | Places a unit's data, marks it `Matching`, names missing symbols, and builds | `python3 tools/promote_unit.py dolphin/os/OSAlarm` **(copy)** | Yes |
| `autogen_game.py land` | Links candidates in batches. Halves a failing batch until it finds the bad one | `python3 tools/autogen_game.py land 50 10` **(copy)** | As `autogen_game.py` |
| `landing/import_patch.sh` | Applies a patch to a clean tree, runs `gate.py`, and leaves the change staged for you to commit. Undoes everything on failure | `tools/landing/import_patch.sh change.patch` **(copy)** | Yes |

Everything is linked now, so `import_patch.sh` is the one that fits most changes: better names, better types, data. It says so when
a patch changes the checks themselves. Undoing uses `git reset --hard`, so don't remove the check for a clean tree.

## 7. Run many agents

These scripts drove the last run, in which 1,199 functions landed in under eight hours. They work with people too.

Each worker gets a "slot", a private copy of the repository with its own build folder, about 170 MB. A result reaches the main
copy only through `finish`, which runs the gate described in [METHODOLOGY.md](METHODOLOGY.md), section 6. **`finish` commits to
git**; it is the exception to section 6 above.

```sh
# (copy) take some functions out with unlink.py first
python3 tools/landing/makequeue.py                                  # write the queue, largest function first
python3 tools/landing/vj.py next 1                                  # slot 1: take a task, reset and build the copy
python3 tools/landing/vj.py check 1 build/wip/work/fn_800C4A34.c    # score and differences
python3 tools/landing/vj.py add 1 fn_800C4A34 build/wip/work/fn_800C4A34.c     # put it into the slot's build
python3 tools/landing/vj.py finish 1 fn_800C4A34                    # LANDED ... or REJECTED: reason
python3 tools/landing/vj.py park 1 fn_800C4A34 "0.98: two registers swapped"   # or give it back
```

[tools/landing/README.md](../tools/landing/README.md) goes through these steps with real output, and says what to watch out for.
The two that matter most:

- **Never wrap `finish` in a time limit.** It waits for its turn.
- `finish` refuses assembly, changes outside the allowed files, and functions that are linked already. To improve a finished
  function, use `import_patch.sh`.

Settings are environment variables, for example `VJ_MAIN` (the main copy), `VJ_STATE` (queue, drafts and slots; by default a
folder beside the main copy, with `-landing` added to its name), `VJ_WORKERS` (how many slots may work at once) and
`VJ_QUEUE=0` (land one function by hand, without the queue). `vj.py` without arguments prints all commands and settings.

| File in `tools/landing/` | What it is | Other games? |
|---|---|---|
| `vj.py` | Slots, queue and gated import | Yes. It expects the game's units in `src/game/`, and needs `gate.py`, `hand_check.py`, `show_asm.py`, `strict_check.py` and `audit_units.py` |
| `makequeue.py`, `remaining.py` | Write the queue; list unfinished functions by size | Yes |
| `unlink.py` | Takes finished functions out again, so that there is something to try | Yes |
| `import_patch.sh` | Section 6 | Yes |
| `BRIEF.md` | The instructions that every worker got | As a model for your own |
| `wave.js` | Starts one agent per slot until the queue is empty, then others that review the comments. It runs only in Claude Code's workflow feature, not in Node | As an example |

The run also had a script that kept it out of the way of the person using the computer. It is not included, because it was fitted to
one machine. The README of `tools/landing/` says what it did.

## 8. Judge a result from outside

`grade.py` decides whether a function landed, without believing the agent. It restores the tools and the expected hash from the
starting commit, removes new files under `tools/`, runs the checks of `gate.py`, and looks for assembly in `src/` and `include/`. It
was used to compare two AI models on the same functions.

```sh
python3 tools/benchmark/grade.py --arm-dir COPY --base COMMIT --fn fn_80152220 --out /tmp/result
```

**Point it only at a copy you can throw away.** It changes files there.

`prompt.md` is the task text that the agents got. `select_functions.py` draws functions at random from a seed. It leaves out those
that were tried before (unless you add `--include-tried`), or that have the same instructions as another function apart from
symbols and numbers. With nothing left to match, it finds none. [tools/benchmark/README.md](../tools/benchmark/README.md) describes
a whole attempt. *Other games:* yes for all three, after changing the text.

## 9. The codec, or any CodeWarrior code

The movie codec in `src/hvqm4/` was built with CodeWarrior. The ProDG tools above give near-zero scores on it. These are made for it:

```sh
python3 tools/cw_check.py --diff src/hvqm4/fn_801F40D8.c      # fn_801F40D8 MATCH want 9 got 9
```

| Tool | What it does | Example | Other games? |
|---|---|---|---|
| `cw_check.py` | Compiles a draft and compares instructions. `--shape` ignores register numbers, `--ver` chooses the compiler | above | Yes: change `FLAGS` |
| `cw_variants.py` | Tries every combination of alternatives that you mark in the draft as `@name[first\|second]@` | `python3 tools/cw_variants.py fn_801F40D8 TEMPLATE.c` | Yes, through `cw_check.py` |
| `cw_search.py` | Searches over small edits. `--declarations` tries only the order of declarations, `--safe` that and the order of statements | `python3 tools/cw_search.py --seconds 20 --budget 300 /tmp/fn_801F40D8.c` | The same, and it needs `match_search.py` |
| `cw_asm.py` | Writes an `asm` function from the disassembly, for code that really was assembly. It matches by construction and proves nothing | `python3 tools/cw_asm.py fn_801F40D8 /tmp/x.c` | Yes |
| `land_codec.py` | Links codec files if `main.dol` still matches. `--commit` as in section 6 | `python3 tools/land_codec.py FILE.c` **(copy)** | Yes |

None of them compares constants or call targets. For this code the hash of the linked file is the proof.

### Compare behaviour in an emulator

These run the original machine code in Unicorn beside a C version built with a modern PowerPC GCC, and compare results and memory. They
helped before drafts matched. **They don't prove a match.** The installation is in [hvqm4_video.md](hvqm4_video.md).

```sh
PYTHONPATH=build/wip/codec-deps python3 tools/verify_hvqm4_audio.py --source src/hvqm4/fn_801F5128.c
# 2,048 cases passed; PCM and every state byte agree with main.dol.
PYTHONPATH=build/wip/codec-deps python3 tools/verify_ppc_arguments.py
# 528 cases passed ...
```

| Tool | What it does | Other games? |
|---|---|---|
| `ppc_emulation.py` | The library behind the other two: loads `main.dol`, compiles C, calls functions | Yes |
| `verify_ppc_arguments.py` | Tests that arguments arrive as they should | Yes |
| `verify_hvqm4_audio.py` | Compares the codec's audio decoder | Only for games with this codec |

## 10. Compilers, linking and data

### Which compiler built the game?

`prodg_probe/probe.py` compiles three small functions with every ProDG version and compares them with the original. Do this
first on a new game.

```sh
python3 tools/prodg_probe/probe.py
```

Here every ProDG version gives the original code for the three functions. *Other games:* yes. Put three small functions of your
game into `probe.c`.

### ProDG code with CodeWarrior's linker

The build runs these for you.

| Tool | What it does | Example | Other games? |
|---|---|---|---|
| `prodg_sda_fixup.py` | ProDG reached all small data through r13, CodeWarrior's linker uses r2 for some of it. Rewrites r2 to r13 after linking | `python3 tools/prodg_sda_fixup.py build/GVJE08/main.elf /tmp/x.elf` (0 changes, already applied) | Yes, if the original never uses r2 that way and the linker script sets both bases equal |
| `patch_object.py` | Changes the alignment of a section in an object, or keeps data that the linker would drop. Edits in place | `python3 tools/patch_object.py /tmp/OSAlarm.o .sbss=4`, on a copy | Yes |
| `prodg_libm.py`, `prodg_libm/` | Makes the compiler for the math library by patching your copy of ProDG 3.8.1. `prodg_libm/libmcc.c` says what differs | `ninja` runs it | Perhaps, for ProDG 3.8.1 games whose math library doesn't match. Nobody has tried |
| `project.py` | dtk-template's build generator, with rules for ProDG and the options `section_align` and `keep_data` | `configure.py` uses it | Yes. It applies the r13 rewrite to every link |

`changes_fmt.py`, `download_tool.py`, `ninja_syntax.py` and `transform_dep.py` come unchanged from dtk-template. The build uses them.

### Place an SDK file and its data

Build first. *Other games:* yes for all of these, if `configure.py` follows dtk-template.

| Tool | What it does | Example |
|---|---|---|
| `data_ranges.py` | Works out where a file's data lies from the addresses its code uses. Prints lines for `splits.txt` | `python3 tools/data_ranges.py dolphin/os/OSAlarm` |
| `find_data.py` | Finds a data section by its contents, if no code refers to it | `python3 tools/find_data.py dolphin/os/OSAlarm .data` |
| `resolve_undefined.py` | Finds the address of a symbol that the linker misses | `python3 tools/resolve_undefined.py OSReport` |
| `name_functions.py` | Names `fn_` placeholders after the compiled functions they equal. **Rewrites `symbols.txt`**. Prints nothing if every function has a name | `python3 tools/name_functions.py dolphin/os/OSAlarm` **(copy)** |
| `keep_strings.py` | Keeps strings of functions that the linker drops. **Edits the source file** | `python3 tools/keep_strings.py dolphin/dvd/dvdfs` **(copy)** |
| `tu_finder.py` | Finds borders between source files: a string stored twice must come from two files. Works for GCC-built games | `python3 tools/tu_finder.py` (at least 6 game files) |

## 11. Known faults

- **A frozen compiler can stop a plain `ninja` build.** Under wibo a compiler sometimes goes to sleep for good: 11 times in 859,028
  starts logged up to 5 December, and far more often in later full builds: many had one or two. If the build stands still without using the processor, stop it with Ctrl-C and run `ninja`
  again. `gate.py`, `landing/vj.py` and the tools that start a compiler themselves have time limits. `decomp.py add`,
  `promote_unit.py`, `autogen_game.py land`, `land_codec.py` and `checkpoint.py` run a plain `ninja`.
- **`decomp.py add` and `promote_unit.py` skip some correct functions.** They print `SKIP` and the reason. It happens when the file
  defines a constant under its `lbl_` name, or when the next function's constants begin with 0.0, which looks like padding.
  `landing/vj.py add` handles more cases; otherwise write the entries in `splits.txt` and `configure.py` by hand.
- **`prodg_sched.py` and `rtl_dump.py` always run the ordinary ProDG 3.8.1 with `-O2`.** The math library and SN Systems'
  debugger library were built differently, so their traces are not exact. For the debugger library, `rtl_dump.py` takes `-G0`
  as an extra argument.

- **`hand_check.py` and `aligned_diff.py` exit with 0 even when the draft differs.** In scripts use `strict_check.py` or
  `decomp.py check`, which exit with 1.
- **`promote_unit.py` and `land_codec.py` need an open unit.** To try `promote_unit.py` in a copy, change the unit to `NonMatching` in
  `configure.py` and delete its data lines from `splits.txt`. For a codec function, delete its file, its block in `splits.txt` and
  its line in `configure.py`, and run `ninja`. After `land_codec.py` refuses a file, run `ninja` to get the good `main.dol` back.
- **`grade.py` reports a function as landed if it was already linked at `COMMIT`.** Choose a commit where it isn't.

## 12. Use them for another game

**Start with `tools/game.py`.** It holds the game ID, the paths, r13 and r2, the address ranges of the code, the compilers, and the
places in `configure.py` where new units go. The expected hash comes from `build.sha1` in the config folder. The other tools read
these and don't repeat them.

What is still specific to this game:

| Where | What |
|---|---|
| `autogen_game.py`, `match_search.py` | Rules and lists that name this game's globals, fields and functions. Rewrite them |
| `strict_check.py` | The `ABSOLUTE` table |
| `decomp.py`, `cw_check.py` | Compiler flags, and the headers that m2c gets |
| `update_status.py` | The codec's totals and the three categories |
| `prodg_probe/probe.c`, the `test_*` and `verify_*` files | Functions of this game |

- **ProDG games only:** the ProDG rules in `project.py`, `prodg_probe/`, `prodg_sched.py`, `rtl_dump.py`, `prodg_libm.py`.
- **Your game uses CodeWarrior?** Then take `strict_check.py` and replace the compile step in `decomp.py`. The check itself
  reads any 32-bit big-endian object file.
- **None of this has been tried on another game yet.** The column "Other games?" comes from reading the code.
