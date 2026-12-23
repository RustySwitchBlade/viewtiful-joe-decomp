# Viewtiful Joe (GVJE08) decompilation

Source code that rebuilds the program of the GameCube game *Viewtiful Joe* (US version, `GVJE08`) byte for byte. You need
your own copy of the game to build it.

**All of the code is source now. The project is not finished:** most of the data still comes from the original file, and
most functions are still named after their address.

## Status

23 December 2026:

<!-- progress:start -->
| Measure | Matched | Total | % |
|---|---|---|---|
| Code | 2,046,512 B | 2,046,548 B | 99.99% |
| Functions | 5,662 | 5,665 | 99.95% |
| Data | 182,160 B | 1,323,416 B | 13.76% |
| Units complete | 4,094 | 4,321 | 94.75% |
<!-- progress:end -->

- **Code.** The exact figure is 99.998%. The three functions that don't count are 36 bytes of alignment padding.
- **Data.** 13.76% is what the build report scores. About 20% is built from source, but the report counts a section of a
  file only if its named symbols match too. 69% of the total is memory that is empty when the game starts, so
  `main.dol` holds nothing for it. [Section 13 of METHODOLOGY.md](docs/METHODOLOGY.md#13-limits) has the breakdown.
- **Units.** A unit is one source file, or one piece of the original that has no source yet. The 227 that are left are
  data and the padding.

The rebuilt `main.dol` has the same SHA-1 as the original, `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. That proves the output
is right. It doesn't show how much of it comes from source, because missing parts are taken from the original. The table
does.

**Not all of the source is C.** About 200 functions, 1% of the code bytes, are assembly, because they were apparently written
that way: the startup code, SN Systems' debugger stub, two vector routines, some library helpers and many low-level
SDK functions. Some of the C functions also contain a few assembly instructions.

What is left to do:

- **Data,** which the project will work on next: write the remaining tables and constants as source, and declare the empty
  memory.
- **Names and types:** 4,740 of the 5,662 functions have a name like `fn_800E906C`. Many small ones were matched by a
  script and still have raw offsets and untyped arguments.
- **Matching aids:** 238 of the 3,928 C files in `src/game` bind a variable to a register or contain an empty `asm`
  statement to get the right bytes. Not all of them say so.
- **Source files:** most functions have a file of their own. The original had fewer, larger files, and only some of
  their borders are known ([docs/game_file_map.md](docs/game_file_map.md)).

## What is in the repository

| Folder | Contents |
|---|---|
| `src/game/` | The game, its C library and its math library |
| `src/dolphin/`, `src/amcstubs/`, `src/OdemuExi2/`, `src/Runtime.PPCEABI.H/` | Nintendo's Dolphin SDK and one Metrowerks runtime file |
| `src/hvqm4/` | Hudson's HVQM4 movie codec |
| `src/libsn/` | Startup code and SN Systems' debugger stub, as assembly source |
| `include/` | Headers |
| `config/GVJE08/` | Names, addresses and sizes (`symbols.txt`), and which range belongs to which file (`splits.txt`) |
| `configure.py` | The list of units, with compiler and flags for each |
| `tools/` | Tools for matching functions, checking them and adding them to the build |
| `equivalents/` | Plain C versions of a few assembly functions, to explain them. Not part of the build |
| `docs/` | Documentation, see below |
| `orig/GVJE08/` | Empty. Your game file goes to `orig/GVJE08/sys/main.dol` |
| `LICENSE`, `LICENSES/`, `THIRD_PARTY.md` | The licences, and which file comes from where |

## Building

The project has only been built on Linux (x86-64). The rule for the game's compiler uses shell syntax and GNU `sed`, so it
won't run in a plain Windows shell. macOS has not been tried.

You need git, Python 3.9 or later (3.13 was used), [ninja](https://ninja-build.org), and a disc image of the US version of the
game that you made yourself. Some of the matching tools also need a C preprocessor named `cpp` (Debian and Ubuntu: package
`cpp`); the build doesn't.

**0. Get the source,** and stay in its folder. All commands below are run from there.

```sh
git clone https://github.com/RustySwitchBlade/viewtiful-joe-decomp.git viewtiful-joe
cd viewtiful-joe
```

**1. Extract `main.dol`.** [decomp-toolkit](https://github.com/encounter/decomp-toolkit) can do it. The first command
downloads the same version that the build uses.

```sh
mkdir -p build/tools orig/GVJE08/sys
python3 tools/download_tool.py dtk build/tools/dtk --tag v1.8.3
build/tools/dtk vfs cp /path/to/game.iso:sys/main.dol orig/GVJE08/sys/main.dol
sha1sum orig/GVJE08/sys/main.dol
```

The last command must print `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. If it doesn't, you have another version of the game.

**2. Build and check:**

```sh
python3 tools/gate.py
```

This configures the project, builds it, compares the result with your `main.dol` and runs the other checks. It says nothing
until it is done, then prints one line, which should be `main.dol: OK; 4651 functions checked, 0 failed`. Without the downloads it
takes a minute or two. It sets a memory limit, and it restarts compilers that freeze. That matters: many full builds on the
computer this was made on had one or two frozen compilers, and a plain `ninja` then waits for ever.

To build without the checks:

```sh
ulimit -v 6000000
python3 configure.py
ninja
```

That has worked when `ninja` ends without an error and prints `build/GVJE08/main.dol: OK`, followed by a progress table.

What to know:

- **Warnings are normal.** A full build prints about 1,570 compiler warnings, some `WARN` lines from decomp-toolkit and a linker
  warning about `_SDA2_BASE_`.
- **The first build downloads its tools:** the compilers (from files.decomp.dev), decomp-toolkit, objdiff, wibo, sjiswrap and
  binutils (from GitHub). None of them is part of this repository. The versions are in `configure.py`.
- **Keep the memory limit.** It caps each process at about 6 GB of address space. A wrong address range once made
  decomp-toolkit ask for about 96 GiB. The limit lasts until you close the shell.
- **The math library needs a changed compiler.** The build makes it on your computer from the downloaded ProDG 3.8.1
  ([docs/prodg_toolchain.md](docs/prodg_toolchain.md)). Don't pass the result on.
- **If a plain `ninja` build stands still** without using the processor, a compiler has probably frozen. Stop it with Ctrl-C and
  start it again.
- **If compilers fail with empty output,** a sandbox may be blocking [wibo](https://github.com/decompals/wibo), which runs the
  Windows compilers. Build outside the sandbox.

## Checking a change

After any edit, run these from the repository root:

```sh
ninja                                   # must print "build/GVJE08/main.dol: OK" (only the table if nothing changed)
python3 tools/audit_units.py            # every source is configured, every configured unit has a source
python3 tools/strict_check.py --linked  # every game function, word by word; about 15 seconds
```

`python3 tools/gate.py` runs `configure.py` and all three, and stops at the first failure. The strict check covers the code
built with the game's compiler; for the SDK and the codec, the hash is the proof.

- **Look at `ninja`'s result, not only at the file.** If a source doesn't compile, the old `main.dol` is still there, and it
  still has the right hash.
- **A match says nothing about names and comments.** Check those by reading.

Corrections and contributions are welcome, as GitHub issues or pull requests. That includes mistakes in names, comments and
these documents.

## Documentation

| Document | What it is about |
|---|---|
| **[docs/METHODOLOGY.md](docs/METHODOLOGY.md)** | How the work was done, what went wrong, and how to do it with another game |
| **[docs/MATCHING_GUIDE.md](docs/MATCHING_GUIDE.md)** | Matching ProDG and CodeWarrior code: symptoms, causes, fixes |
| **[docs/TOOLS.md](docs/TOOLS.md)** | The tools by task, with examples, and which ones you can reuse |
| [docs/prodg_toolchain.md](docs/prodg_toolchain.md), [docs/prodg_wiki.md](docs/prodg_wiki.md) | The game's compiler, ProDG |
| [docs/prodg_matching_guide.md](docs/prodg_matching_guide.md), [docs/gcc295_alloc_order.md](docs/gcc295_alloc_order.md) | Working notes on matching ProDG code |
| [docs/TECHNIQUES.md](docs/TECHNIQUES.md) | The raw log of techniques, newest first. Some early entries are corrected by later ones |
| [docs/game_file_map.md](docs/game_file_map.md) | Which region was built with what, and known borders between source files |
| [docs/function_names.md](docs/function_names.md) | Named game functions, with the evidence for each name |
| [docs/sn_debugger_stub.md](docs/sn_debugger_stub.md) | SN Systems' debugger stub |
| [docs/movie_mvpl_mapping.md](docs/movie_mvpl_mapping.md), [docs/hvqm4_decode.md](docs/hvqm4_decode.md), [docs/hvqm4_video.md](docs/hvqm4_video.md), [docs/hvqm4_audio.md](docs/hvqm4_audio.md) | The movie player and its codec |
| [docs/sdk_stamp_index.md](docs/sdk_stamp_index.md), [docs/reference_index.md](docs/reference_index.md) | Which public project has which version of the SDK, and other references |
| [docs/status.md](docs/status.md) | The progress table, split by game, SDK and codec |
| [docs/symbols.md](docs/symbols.md), [docs/splits.md](docs/splits.md), [docs/common_bss.md](docs/common_bss.md), [docs/comment_section.md](docs/comment_section.md), [docs/dependencies.md](docs/dependencies.md) | dtk-template's pages about the configuration files, and about installing Python and ninja. What the last one says about Windows and macOS was not tried here |

## How the work was done

**AI coding agents did nearly all of it. I have next to no programming knowledge. Agents made nearly all of it** the reconstructed C, the tools and the documents. Claude Code, Codex and OpenCode (Deepseek)
were used. I set the goals and the rules, approved changes to the checking tools, and decided the exceptions.
Of the project's 2,710 commits, 2,493 name an agent as co-author. That history is not published.

The work ran from 30 October to 23 December 2026. Programs decided what counted, not the agents. The rule was
that a function counts only when the whole game, rebuilt with it, still has the right hash. On the last two days the code
went from 51% to 99.998%, with many agents working in parallel in private copies. That built on seven weeks of headers,
notes, tools and solved functions. I would say that this sudden jump came from the recent update in Opus' capabilties. 

Running a bench mark with Opus 5.6 and Fable 5.2, both on high effort, for Decomp work, Opus is the significantly better choice. It is faster and cheaper. Opus beat Fable in all but 1 of the hardest functions left in the game. 

Two things follow from this for you as a reader:

- **The bytes are checked, the meaning is not.** Names, types and comments were inferred from machine code. Reviews by other
  agents led to hundreds of corrected comments, and some of the reviews were wrong too. Expect more mistakes.
- **This is not the original source.** Different C often compiles to the same bytes.

[docs/METHODOLOGY.md](docs/METHODOLOGY.md) has the details, including the failures.

## Another decompilation of this game

[braheezy/vjoe-unmasked](https://github.com/braheezy/vjoe-unmasked) is a separate byte-matching decompilation of the same
version of the game. It started earlier, and it was also made with AI agents. The two projects were done independently, and
both have about 99% of the code in C. The main differences:

- **Assembly functions:** about 200 functions in each project are assembly. That project takes them from your copy of the
  game during the build. This one has them written out as assembly source, so every function has source in the repository.
- **Data:** that project uses the original data. This one has 13.76% of it as source so far.
- **Set-up:** that project sets itself up with one command and also runs on Apple Silicon Macs.

## Credits and licences

The project's own text is released under [CC0 1.0](LICENSE). **Some files come from other projects or follow their code, and
keep their own licences.** CC0 doesn't cover those. Their licence texts are in [LICENSES/](LICENSES/), and
[THIRD_PARTY.md](THIRD_PARTY.md) lists them file by file. Read it before you reuse anything.

This project builds on:

- [encounter/dtk-template](https://github.com/encounter/dtk-template) and
  [decomp-toolkit](https://github.com/encounter/decomp-toolkit): the build system it started from
- [zeldaret/tww](https://github.com/zeldaret/tww): 75 of the 118 SDK source files are adapted from it
- [doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004): structure and names of the SDK's sound libraries and font
  code
- [doldecomp/mkdd](https://github.com/doldecomp/mkdd): second reference for the SDK's EXI library
- [Tilka/hvqm4](https://github.com/Tilka/hvqm4), based on work by hcs: names, types and helper functions of the movie
  codec, which is published under the same licence (LGPL-2.0-or-later)
- newlib, Sun's fdlibm and GCC: the C library, the math library and the compiler's runtime
- [wibo](https://github.com/decompals/wibo), [objdiff](https://github.com/encounter/objdiff),
  [m2c](https://github.com/matt-kempster/m2c) and [decomp-permuter](https://github.com/simonlindholm/decomp-permuter)

## Legal

*Viewtiful Joe* belongs to Capcom. Its program also contains libraries by Nintendo, SN Systems, Hudson and Metrowerks. This
project is not affiliated with any of them, nor endorsed by them.

The source was reconstructed from the game's program. The repository has no `main.dol`, no disc file and no game asset. It also
has none of the program code for the sound processor: the build takes that from your own `main.dol`. Some source files do hold
constant tables from the game, for example for sound and character codes, and strings, because the code can't match without
them.

The CC0 dedication covers only the rights that the project's contributors have in their own work. It gives no permission for
anything that belongs to these companies.

The repository can't replace the game. You need your own copy to build it, and to play it.
