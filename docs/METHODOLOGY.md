# How the code was matched

This document explains how the machine code of a GameCube game, *Viewtiful Joe* (GVJE08), was turned back into source
that compiles to the same bytes. AI coding agents (Claude Code, Codex and OpenCode) wrote nearly all of that source.
Automatic checks, not the agents, decided what counted. It is written so that you can try the same with another game. Nobody
has done that yet, so read the advice as one project's experience.

**State on 23 December 2026**, from the build report:

| | Matched | Total | |
| --- | --- | --- | --- |
| Code | 2,046,512 bytes | 2,046,548 | 99.998% |
| Functions | 5,662 | 5,665 | the other three are 36 bytes of alignment padding |
| Data | 182,160 bytes | 1,323,416 | **13.76%** |

The code is done. The project is not: most of the data still comes from the original file (section 13 explains the figure), and
most functions are still named after their address.

The five things that mattered most:

1. **Find out which compiler built each region before writing any C.** The project got this wrong three times. The wrong
   compiler looks exactly like "hard functions".
2. **Put one mechanical gate between the agent and the result.** A function counts when the gate has rebuilt the whole
   game with it. An agent saying "it matches" counts for nothing.
3. **Test the checker by planting mistakes.** It was wrong in both directions before that.
4. **Give every agent a private copy, and bring results together through one locked import** that can undo itself.
5. **When a function won't match, look for a wrong type, prototype or compiler.** Searching through variations was slow,
   and some of what it found was wrong C with the right shape.

The compiler-specific tricks are in [MATCHING_GUIDE.md](MATCHING_GUIDE.md).

**About the evidence.** Dates, counts and times come from the project's commit history, build reports and run logs. Not all
of those are published. Dates are in 2026. What was not recorded is listed in section 13.

## 1. What "matching" means

A function matches when your source, built with the right compiler and flags, gives the original machine code exactly:
the same instructions, registers, order, constants and addresses.

The proof is the whole file. The build links everything into a new `main.dol` and compares its SHA-1 with the original's
(`d146bb1d3ee33a3350a5c22117f64b65cd19296d`).

### What the hash does not prove

**It does not tell you how much has been reconstructed.** Whatever is not written yet is cut out of the original file and
linked in. The hash was therefore right on the first day, with almost no source, and it is right today although most of
the data is still taken from the original.

It can even be right by accident: if a source file goes missing, the build uses the original's piece instead.

So two things have to be reported together:

- the hash, which says the output is correct;
- the number of **bytes** that come from source, which says how much of it is yours.

Report bytes, not functions. On 1 November a script matched 1,713 small functions, which was 5.5% of the code. From 27 to 29
November, 148 functions brought 12.2%.

**It says nothing about meaning.** Names, types and comments can be wrong in code that matches perfectly (section 11).

**It does not show the original source.** Different C often compiles to the same bytes.

**"From source" is not the same as "C".** Code that was apparently written in assembly in the first place is assembly
here too: the startup code, SN Systems' debugger stub, two vector routines, small library helpers and many low-level
SDK functions. That is just under 200 functions and about 1% of the code. A few C functions also contain some assembly
instructions, because the original apparently did.

## 2. The set-up

| Part | Used for |
| --- | --- |
| [decomp-toolkit](https://github.com/encounter/decomp-toolkit) (dtk) and its project template | Cuts the original `main.dol` into pieces, disassembles it, and generates the build |
| `config/GVJE08/symbols.txt` | Name, address and size of every function and object |
| `config/GVJE08/splits.txt` | Which address ranges belong to which source file |
| `configure.py` | The list of units, with compiler and flags. A unit is one source file, or one piece of the original that has no source yet. `Matching` means "link this from source" |
| The original compilers, run on Linux through [wibo](https://github.com/decompals/wibo) | Nothing else gives the same bytes |
| [m2c](https://github.com/matt-kempster/m2c), [objdiff](https://github.com/encounter/objdiff), [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) | A decompiler for first drafts; a viewer for differences; a program that tries random variations of a draft |
| `tools/` | This project's own checking, matching and landing tools ([TOOLS.md](TOOLS.md)) |

"Landing" or "linking" a function means three edits: the source file, its address ranges in `splits.txt`, and one line in
`configure.py`. Then the game is rebuilt.

*Viewtiful Joe* is unusual because the game was built with SN Systems' ProDG, which is based on GCC 2.95, while the
SDK was built with CodeWarrior. Everything goes through CodeWarrior's linker, which needs two small fixes for ProDG
objects ([MATCHING_GUIDE.md](MATCHING_GUIDE.md), section 6).

## 3. Identify the compilers first

No amount of rewriting helps if the compiler or a flag is wrong. The usual symptom is many tiny functions in one address
range that all score near zero.

| Region | Built with |
| --- | --- |
| Game code, C library | ProDG 3.8.1, `-O2` |
| SN Systems' debugger library | the same, plus `-G0` |
| Math library | a slightly different ProDG build, reconstructed here |
| Nintendo SDK | CodeWarrior GC/1.2.5n |
| Movie codec | CodeWarrior GC/1.3.x, `-sdata 0` |
| Startup code, debugger stub | hand-written assembly |

What to do:

- **Look at how functions begin**, how registers are copied and how they are saved. Each compiler has its habits.
- **Compile three small functions you are sure of with every version you have**, and compare (`tools/prodg_probe/`).
- **Search the file for version strings.** Nintendo's libraries carry build dates, and public decompilations often
  have the same build. Here the SDK part started from [zeldaret/tww](https://github.com/zeldaret/tww); origins and licences are
  in [THIRD_PARTY.md](../THIRD_PARTY.md).
- **Ask whether it was compiled at all.** No flag matches hand-written assembly.

Three wrong labels, and how long they stood:

| Wrong label | Until | What was true |
| --- | --- | --- |
| The movie codec was built with the game's compiler | 3 November | CodeWarrior |
| The debugger code is Metrowerks' MetroTRK, because it exports `InitMetroTRK` | 23 December | SN Systems' own stub, in assembly. None of MetroTRK's 140 functions is in it |
| No available compiler can match the math library; do not retry | 12 November to 23 December | The game's compiler with four more flags and different built-in cost settings |

The last one is the most useful. The notes said "impossible" after four functions. In the end 35 functions (20,080 bytes)
matched, once the question became which *constants inside the compiler* would explain the differences, and a copy of the
compiler was patched to test it.

> **Rule:** when you write down "impossible", write down the evidence next to it. Later readers will believe the word.

## 4. The order of work

What was done, and what it brought:

| When | What | Code at the end |
| --- | --- | --- |
| 30 October | Set-up; SDK files from a public decompilation | 6.3% |
| 31 October to 1 November | First game functions by hand, then small ones by script | 18.3% |
| 2 to 8 November | Near misses, one at a time; the strict checker | 26.8% |
| 11 to 26 November | C library; one 10,776-byte function | 29.6% |
| 27 to 29 November | Large functions, written file by file | 41.8% |
| 3 to 19 December | SDK libraries, small game functions by size, the movie codec | 51.5% |
| 22 to 23 December | All remaining functions, largest first, many agents in parallel | 99.998% |

The last two days brought almost half of the code, but they used seven weeks of headers, prototypes, notes, tools and
solved neighbours, and newer AI models. Nothing here separates those effects.

What the table suggests for the next game:

1. **Write the strict checker first**, before the count of "matched" functions means anything. Then get public library code
   out of the way.
2. **Let a script take the trivial functions.** `tools/autogen_game.py` tried templates and cleaned-up m2c output and landed about 2,000
   functions. It stopped being useful at about 128 bytes: up to 400 bytes, about 30 of 1,680 tries landed; up to
   800 bytes, none of about 1,000. Its output has raw offsets and no names.
3. **After each match, look for functions of the same shape** and swap symbols and constants (`tools/twin.py`).
4. **Don't grind at near misses.** 4 to 8 November took 631 commits for 4.2% of the code.
5. **Then take the largest functions first.** In the last run, functions of 600 bytes or more were 627 of 1,141 and held
   79% of the bytes.
6. **Write neighbours as one file when they share a constant pool.**

## 5. The loop for one function

1. Read the original assembly, with constants and call targets filled in.
2. Read two or three solved neighbours. They share structs, prototypes and habits.
3. Write C as a person would have written it, with typed struct fields. Don't repair decompiler output: it shows
   what the compiler made, not what it was given.
4. Compile and compare. Then fix one property at a time, in this order:
   1. **stack frame**: its size, and where each local lives;
   2. **shape**: which blocks exist, in what order; compare with register numbers hidden;
   3. **instruction count**: a wrong count means a wrong construct;
   4. **order of stores**, one run at a time;
   5. **registers**, last.
5. If the instructions are right but the order is wrong, ask the compiler why (`tools/prodg_sched.py`) before trying other
   orders.
6. Add the function to the build and compare the hash. Nothing before that is proof.

### Example: one instruction short

`src/game/fn_8005C608.c`. The original stores a byte and reads it straight back:

```
    andi.  r0, r3, 1
    li     r0, 2
    beq    L
    li     r0, 1
L:  stb    r0, 0x93(r31)
    lbz    r0, 0x93(r31)      <- why?
```

A draft with `e->state93 = (fn_8019D630() & 1) ? 1 : 2;` leaves the `lbz` out, because the value is still in a register. This
matches:

```c
if (fn_8019D630() & 1) {
    e->state93 = 1;
} else {
    e->state93 = 2;
}
```

The two stores are joined into one late in the compiler, after the step that would have reused the register. The machine code
shows one store; this source has two. GCC 2.95 does this often, and it decided many functions.

### Example: a search that could not have worked

`src/game/fn_80152220.c` had every instruction right and two of them swapped. A search over 8,000 variations found
nothing. The compiler's own trace then showed why: a field was written through a cast pointer, and the compiler has to
assume that such a store can overlap a global. With the field written as `other->position184.x`, it matched.

[MATCHING_GUIDE.md](MATCHING_GUIDE.md), section 3.1, has a similar case, where wrong return types of called functions were
the reason.

### Matching aids

Sometimes a draft gets the right bytes only with a trick: a *register pin*, which ties a C variable to a chosen register, or
an *empty barrier*, an `asm` statement without instructions that keeps the compiler from moving code across it. These are
called *matching aids* here. They say nothing about the original source.

## 6. The verification gate

In the last run every game function went through the same steps. One command did them,
`finish` in `tools/landing/vj.py`:

1. Look at what the worker changed. Refuse anything outside the allowed files.
2. Take the lock on the main copy. Refuse if it has uncommitted changes.
3. Merge the change into the current version. Refuse if somebody else changed the same thing or two files claim the same
   addresses.
4. Write down which files are about to change, then change them.
5. Configure, build everything, compare the hash, run the audit and the strict check of **all** linked functions.
6. Commit and log, one commit per request.
7. If anything fails, put every file back, rebuild, and say why.

Why each check is there:

| Check | What it stops | A mistake behind it |
| --- | --- | --- |
| Configure and build must succeed | An old, correct `main.dol` left on disk after a failed build still has the right hash | Noted twice in the log, after a failed configure and after a script that stopped half way. No wrong commit from it is known |
| **Hash** of `main.dol` | Everything the other checks don't know about | `fn_8002C1AC` called a function inside an `if` where the original always calls it. Every instruction compared equal, because the comparison ignored branch targets |
| **Unit audit** (`tools/audit_units.py`): every source file is configured, every configured unit has its source | A correct hash made with the original's code | On 2 November two functions turned out to be counted as matched that had never been in the build |
| **Strict check** (`tools/strict_check.py`): every word, constant, call target and global against the original, without linking | Drafts that only look right, before they cost a build. It names the function and the word | `fn_80024EAC`: every instruction matched, but its constants ran over the first constant of the next file |
| All linked functions, not just the new one | A changed header or range that breaks someone else's function | None on record |
| The function must be in a unit marked `Matching` | Reports about functions that are not linked | The same two functions |
| No assembly instructions in the new source | Copying the original's assembly, which always matches | Two functions landed that way in November (section 7) |
| Only game sources, headers and three config files may change | An agent changing the checker, the flags or the expected hash | None known. Refusals were not logged |
| No uncommitted changes in main | Committing somebody else's half-finished work | A killed landing (section 8) |

The strict check covers the game's code. For the SDK and the codec, the hash is the only proof. Assembly files and
replacements of functions that were already linked were imported separately, under the same lock and with the same checks.

**Keep all of the checks.** They failed at different times. On 5 December the strict check passed `fn_80069AC8` although its constants
were four bytes off, because the word at the wrong address also held 0.0. The hash caught it. The hash, in turn, can't
see that a source file is missing. The audit can.

## 7. Test the checker

The checker decides what is true in the project, so it needs tests of its own. `tools/test_strict_check.py` takes linked,
correct sources and breaks them on purpose, one mistake at a time:

- call a different function;
- use a different global;
- change a float constant;
- move a statement into an `if`.

It keeps only the mistakes that a plain instruction comparison cannot see, and the strict check has to catch every one. On 3
November there were about 2,000. At the end there were 5,128, all caught.

### What was wrong with the checks

| When | Fault | Found by |
| --- | --- | --- |
| Until 3 November | **False matches.** The first comparison dropped constants, call targets, globals and branch targets | The hash |
| 3 November, for almost seven hours | **False rejections.** A fix to the comparison broke one spelling of a float test. 736 of the 2,363 functions left contained the instruction, and those using condition register 0 could not count as a match however correct they were | Not recorded |
| 5 December | **A gap.** Addresses stored in data, such as a table of functions, were skipped | A planted mistake: one of 3,166 got through |
| 23 December | **The test suite itself skipped functions** that follow an empty function in the same file. Five planted mistakes had gone unnoticed | Not recorded |
| 8 November to 23 December | **Copied instructions counted as C.** The automatic matcher had accepted two game functions, `fn_8018AC50` and `fn_8018A990`, with instructions of the original written as inline assembly. The rule against it existed, but no program enforced it yet. Both are plain C now | Reading the source while this public version was prepared |
| 23 December | **Gaps in the check for assembly.** It ignored everything after a `//` comment and accepted `if (x) asm("sync")`. The corrected check found no game source that the old one had missed | Reading the check for the same reason |

Two more rules came out of this:

- **An agent may not change what counts as a match.** For the gap of 5 December, the agent wrote a proposal with the evidence, a
  patch and nine tests, and left the checker alone. The owner approved it a week later.
- **A test that cannot run must stop everything.** The compiler freezes now and then. If that were treated as an ordinary error, a
  skipped case would look like a passed one.

Judging from outside has its own faults. A separate program that graded a benchmark of these agents wrongly refused two
correct results, because its own set-up had hidden a build tool from it.

## 8. Many agents at once

The arrangement went through four stages. Most changes followed a failure.

| Arrangement | What went wrong |
| --- | --- |
| One checkout, one agent | A killed landing left its unit in the configuration. The next one would have committed it without its source |
| One checkout, several agents with address ranges of their own | One agent committed another's files; a session that died left 11 configured units without a source and had deleted one that was still in use; 21 rows of notes were lost and had to be restored |
| Read-only checkout, a scratch folder per agent, one coordinator that links | Matching went well. The coordinator's session died with 11 finished functions not linked |
| **Private copies, a queue, a gated import** | The import became the bottleneck, and one was killed half way (below) |

How the last one works:

- **Queue.** All functions left, largest first. One of 600 bytes or more is a task. Smaller neighbours are grouped, at
  most four functions and 1,500 bytes.
- **Slots.** Every worker has a numbered private copy with its own build folder. Taking a task resets the copy to the
  current main version, builds it, checks its hash, and puts the original assembly and earlier notes in a work folder.
- **One session, one task.** The agent lands it or gives it back, and stops.
- **Import through the gate**, under one lock.
- **Give back** with a one-line reason and the draft. After four tries it goes to a list for a person.

### The import becomes the bottleneck

In one early hour there were 148 imports for 148 functions, one every 24 seconds. Workers were waiting. After that, requests
waiting at the same time were checked **together**, up to eight, each still with its own commit. If the group failed, the first
was tried alone and the others tried again. In the last hour, 309 functions went in with 72 imports.

### An import must be able to undo itself, even when killed

Less than two hours into the run, an import was found half done in the main copy, with no process behind it. The three workers
that came next did what the brief said: they stopped, saved their finished work and reported it. After that the tool wrote a
**journal** before touching anything, so that the next import can clean up after a dead one, and the brief said never to put a
time limit around an import. The published version can also undo an import that was killed between the commits of a group.

### The numbers

On 23 December, in a little over seven and a half hours: 1,199 functions in 829 commits, of which 1,141 were the game's own
(882,072 bytes). The first six batches were recorded in full: 349 agent sessions including the reviewers, 292
functions landed, 289 of them in the first session of this run that took them. Many had been
tried in earlier weeks. The median session took 6 to 9 minutes, depending on the batch.

All of it ran on one ordinary desktop computer that was in use at the same time. Everything had idle priority except the imports, which
ran at low priority because others waited for them. At most three copies built at once, every build and search had a memory
limit, and a small script set the number of workers from the load. It was allowed 6 to 24; its log shows 12 to 24.

## 9. The brief

Every worker in the last run got a brief of about two pages. It changed a little during the run. This is the last version,
shortened. [tools/landing/BRIEF.md](../tools/landing/BRIEF.md) has all of it, with paths, commands and document names adapted
to this repository.

```text
Take ONE task, land it, stop.

1. `next` gives you the task, a fresh private copy, and the original assembly.
2. Write C and get it to match.
3. `add` puts it into the build of your copy.
4. `finish` imports it. You are done when it prints LANDED. If it prints REJECTED, read the reason.
   Never claim a landing that `finish` did not print.

Rules
- Write only inside your copy. Never push. Don't edit the tools, the expected hash or the compiler flags.
- No assembly. An empty barrier or a register pin is a last resort, with a comment that says so.
- No mention of an AI model or tool in the source.
- One compile at a time, under a memory limit. No search longer than 5 minutes.

Method
- Read two or three linked neighbours first. Write natural C; don't repair decompiler output.
- Typed struct fields, not pointer casts.
- Frame, then shape, then instruction count, then store order, then registers.
- Read the first entry of the technique log before you write, and the rest if a few drafts don't converge.

What you leave behind
- Comments say only what the code or a linked source proves. Neutral names are fine.
- No reads of uninitialised variables. The C has to be right, not only match.

If it won't land
- Stop when you are out of distinct ideas (not variations of one), or after about 75 minutes.
- Save the best draft and a log: the score, what differs and why you think so, what you ruled out.
```

The import refused sources that named an AI model or tool. That is why the source comments don't say who wrote them. The README
does.

What seemed to help (none of these was tested on its own):

- **A definition of done that a program prints.**
- **Permission to stop.** An exact note of what is in the way is a useful result. 424 of the 1,199 functions had notes or
  drafts from earlier attempts.
- **A log of techniques ([TECHNIQUES.md](TECHNIQUES.md)) that every worker reads and adds to.** Each report had a field for one
  technique that was not in the log yet, as symptom and fix. That run added 367 entries.
- **Fresh sessions.** Knowledge lives in files, not in a conversation, so a session that dies costs at most one task.

### What stayed with a person

Agents stopped and asked about these, and the answers were written down:

- every change to what the checker accepts;
- using a patched compiler for the math library;
- the exceptions to "no assembly": two SDK helpers, one line each in three functions of SN's library, the debugger stub,
  the startup code;
- keeping one read of a value the original never sets, with a comment, because the original does it too;
- publishing anything.

### Were the agents good enough?

On 22 and 23 December two AI models were compared on this project ([tools/benchmark/](../tools/benchmark/README.md)): one
function per attempt, a fresh session, a private copy, 30 to 60 minutes, and a separate program as the judge. Traces of other
benchmark attempts were removed. The project's notes and older drafts were left in, and for some of the harder functions the
task text said where they were. All 116 valid attempts landed, on 52 functions, 20 of which had been tried before without
success. Two more were cut off by a network error and repeated; a short trial run is not counted. The median attempt took 2.7
minutes.

This does not say how they would do on a new project. They could read seven weeks of notes, headers and solved neighbours, and
for some functions an unfinished draft. It did show that the rest was within reach, and the big run started the same morning.

## 10. What decides hard functions

Most of them came down to a few causes: the compiler or a flag, the prototype of a called function, a cast where a struct field
belongs, code that was written twice, the border of a source file, or signed against unsigned.
[MATCHING_GUIDE.md](MATCHING_GUIDE.md), section 1, lists them in the order worth checking, with their symptoms.

A missing symbol can look just as hopeless. Graphics writes seemed to need pinned registers until the hardware address got its
proper name. One function had been stuck at a score of 0.551 for fifty drafts (a score says how alike two instruction lists
are, from 0 to 1). A plain rewrite matched in six compiles.

Two warnings:

- **Scores mislead.** A search candidate at 0.989 had changed how a comparison treats NaN. Another at 0.954 passed an
  uninitialised register. A very low score often meant the wrong compiler. Search results need a person or a careful agent to
  read them.
- **"It's register allocation" was usually wrong.** On 4 November the notes said that about the functions then parked. Two of them
  landed the next day from plain source or correct register names, and in the end all of them did.

Search did help with small functions and with drafts that were already close. As a way out of not understanding something, it
failed: four runs of about 16 hours each ended with nothing, and so did about 150,000 variants of one codec function.

## 11. After matching: making it readable, and correct

Matching says nothing about comments and names, so other agents read each batch afterwards. They were told **not** to check the
match, but to look for false comments, guesses stated as facts, uninitialised reads, unmarked matching aids and leftovers.

- They proposed **348 corrections to comments**. A tool applied them, in 289 files, and refused any that changed code. How many
  of the 348 it skipped was not recorded.
- They left **91 notes on the code**. A few only confirm something. The rest are about wrong field names, prototypes that disagree, array sizes that run over other fields.
- One clean-up commit then changed 284 files without changing the output. With the right types, several register pins,
  casts and barriers were no longer needed.

A typical false comment sounds right and is slightly wrong. One said "up to five smaller launches". There are always five,
and the first is not smaller.

**The reviewers were wrong too.** Two of them disagreed about which field is the camera's position and which is its target. The
later one asked for a rename in at least ten files, which would have been the wrong way round. The assembly settled it.
Check reviewers as you check authors.

Limits of the clean-up:

- 238 of the 3,928 C files in `src/game` still have a register pin or an empty barrier. Not all are labelled.
- Two pointer fields are known to have the wrong type, and four guessed array sizes run over other fields.
- Many of the functions matched by script still have raw offsets and untyped arguments.

## 12. What else went wrong, and what it cost

Failures that are not described above:

| What | Cost |
| --- | --- |
| "SDK 100%" in the status table | It meant "of the files configured so far". 68,664 bytes in the SDK's address range were missing |
| An agent left in a loop with nothing to do, 12 to 18 November | Most of that run went into 1,140 empty turns. Later versions stop by themselves |
| Two tasks that needed a decision, not work | Nine sessions reported the same two questions, because the queue had no state for "waiting for an answer" |
| A network outage | 27 worker sessions and 9 reviewers lost; nothing imported for 30 minutes. The functions that had not landed went back in the queue |
| Compilers that freeze under wibo, about 1 start in 78,000 | One frozen compile stopped the test suite for 53 minutes. The tools have time limits now; a plain `ninja` build has none |
| A sandbox that blocked the compiler | Empty output that looked like a source problem |

## 13. Limits

- **Data: 13.76%** is what the build report scores. 20.3% (268,780 of 1,323,416 bytes) lies in files that are built from
  source. The difference is a rule of the report: it scores a section of a file only if its named symbols match too. The
  source files rebuild 87,028 of the 96,476 bytes of `.rodata` identically, for example, and 2,280 of them are scored.

  The total also says less than it seems to:

  | Data | Bytes | Built from source |
  | --- | --- | --- |
  | `.bss`, `.sbss`: memory that is empty when the game starts | 917,424 (69% of the total) | 128,316 (14%) |
  | `.data`, `.rodata`, `.sdata`, `.sdata2`: starting values | 405,992 | 140,464 (35%) |

  `main.dol` holds nothing for the empty memory. What is missing there is declarations, and one block alone has 333,024 bytes.
  Of the 265,528 bytes of starting values without source, 254,960 are `.data`: about 2,060 tables, mostly numbers, some with
  pointers. They still come from the original. Data is the next thing the project will work on.
- **Names.** 4,740 of the 5,662 functions still have an address for a name. Of the 4,550 functions that are the game's
  own, nine have a name so far. Those were given by this project, from the code or from watching the game.
- **Meaning is inferred.** What a function does and what a field holds is the project's reading of the code. Variable
  names, helper functions and file boundaries are guesses unless a string or a constant pool shows them.
- **One compiler is a reconstruction.** The build that SN Systems used for the math library has not been found. The project
  uses a patched copy that gives the same code.
- **Not known:** how many imports the gate refused, how many attempts there were in all, tokens and cost for most of the
  project, and how many hours a person spent.

There is another public matching decompilation of this game, [braheezy/vjoe-unmasked](https://github.com/braheezy/vjoe-unmasked).
It is a separate project, and nothing here is known to come from it. The [README](../README.md#another-decompilation-of-this-game)
compares the two.

## 14. Do this for your game

**Before writing C**

- [ ] Get a build that splits the original, links it back and gives the right hash.
- [ ] Map the binary by compiler. Test versions and flags on three small functions.
- [ ] Find version strings; look for public decompilations of the same libraries. Check their licences.
- [ ] Decide what may count as "matched", and who may change that.

**The checks**

- [ ] Compare every word, with addresses, constants and branch targets.
- [ ] Audit that every configured unit has a source, and every source is configured.
- [ ] Break correct sources on purpose and see that the checker notices. Run this again as the project grows.
- [ ] Require a successful build as well as the right hash.
- [ ] Refuse assembly, except where you have decided that the original was assembly.

**The agents**

- [ ] One private copy each. Nobody writes to main by hand.
- [ ] One command that checks, imports, commits, and undoes itself on failure or after a crash.
- [ ] Let it check several results at once when a queue forms.
- [ ] A two-page brief: what "done" is, what is forbidden, when to stop, what to write down.
- [ ] A state for "needs a decision".
- [ ] One technique log, with symptom, fix and example. Mark each "impossible" with its evidence.
- [ ] Limits on memory and time for every command, and a stop when workers die one after another.

**For each function**

- [ ] Neighbours first, natural C, typed fields.
- [ ] Frame, shape, count, stores, registers, in that order.
- [ ] Prototypes and types before permutations.
- [ ] Label every matching aid.

**Afterwards**

- [ ] Have the comments and types reviewed separately, and check the reviewers against the assembly.
- [ ] Publish bytes from source next to the hash, and say what is still missing.
