# Third-party code and licences

The project's own text is released under CC0 1.0 ([LICENSE](LICENSE)). Some files contain or follow code from other projects.
Those parts keep their own terms, listed here; the texts are in [LICENSES/](LICENSES/). **UNCONFIRMED** marks a licence or an
origin that nobody has checked at the source.

## Overview

| Part | Origin | Licence | Files |
| --- | --- | --- | --- |
| Project template | encounter/dtk-template | CC0-1.0 | [1](#1-project-template) |
| Dolphin SDK sources and headers, Metrowerks C headers | zeldaret/tww | CC0-1.0 | [2](#2-dolphin-sdk) |
| Structure and names of the SDK's AX, AXART, SYN, SEQ and OSFont | doldecomp/dolsdk2004 | none stated by that project | [2](#2-dolphin-sdk) |
| HVQM4 movie codec: names, types, helper functions and some statement order | Tilka/hvqm4 | LGPL-2.0-or-later | [3](#3-hvqm4-codec) |
| Math library | fdlibm (Sun), as shipped in newlib | Sun's notice, which must be kept | [4](#4-math-library) |
| C library | newlib | several BSD-style licences; the notices of some files are **UNCONFIRMED** | [5](#5-c-library) |
| 64-bit helpers and start-up of constructors | GCC 2.95 libgcc2 | GPL-2.0-or-later, partly with an exception for linked programs | [6](#6-gcc-runtime) |
| Compiler patch for the math library | GCC 2.95 | GPL-2.0-or-later | [7](#7-compiler-patch) |
| `tools/ninja_syntax.py` | Ninja | Apache-2.0 | [8](#8-ninja_syntaxpy) |

## 1. Project template

[encounter/dtk-template](https://github.com/encounter/dtk-template), CC0-1.0. The project started from it.

- Unchanged: `LICENSE`, `.flake8`, `.gitattributes`, `.vscode/`, `tools/__init__.py`, `tools/changes_fmt.py`,
  `tools/decompctx.py`, `tools/download_tool.py`, `tools/ninja_syntax.py` (section 8), `tools/transform_dep.py`,
  `docs/common_bss.md`, `docs/dependencies.md`, `docs/symbols.md`, `config/GVJE08/config.example.yml`.
- Changed: `.gitignore`, `configure.py`, `tools/project.py`, `docs/comment_section.md`, `docs/splits.md`.

`config/GVJE08/ldscript.tpl` is based on the linker script of
[decomp-toolkit](https://github.com/encounter/decomp-toolkit) (MIT or Apache-2.0; the Apache text is in
[LICENSES/Apache-2.0.txt](LICENSES/Apache-2.0.txt)).

## 2. Dolphin SDK

The game contains Nintendo's Dolphin SDK. Its source here is a reconstruction. It is not Nintendo's source code, and
none of the licences below is Nintendo's.

### From zeldaret/tww (CC0-1.0)

[zeldaret/tww](https://github.com/zeldaret/tww), a decompilation of *The Wind Waker*. Adapted; many files are unchanged.

- Everything in `src/dolphin/ai/`, `ar/`, `base/`, `db/`, `dsp/`, `gx/` (except `GXStubs.c`), `pad/`, `si/`, `vi/`.
- `src/dolphin/card/`, except `CARDDelete.c`; `src/dolphin/dvd/`; `src/dolphin/exi/EXIBios.c`
  (changed to this game's version with [doldecomp/mkdd](https://github.com/doldecomp/mkdd), CC0-1.0, as a second reference);
  `src/dolphin/mtx/mtx.c`, `mtx44.c`, `mtxvec.c`, `vec.c`.
- `src/dolphin/os/`, except `OSFont.c`, `OSMutex.c`, `OSReboot.c` and `__check_pad3.c`.
- `src/amcstubs/AmcExi2Stubs.c`, `src/OdemuExi2/DebuggerDriver.c`, `src/Runtime.PPCEABI.H/__va_arg.c`.
- `include/dolphin/`, except `__ax.h`, `__syn.h`, `ax.h`, `axart.h`, `mix.h`, `seq.h` and `syn.h`; `include/global.h`,
  `include/OdemuExi2/`, `include/odemuexi2/`, `include/TRK_MINNOW_DOLPHIN/`.
- `include/msl/`: headers of Metrowerks' C library, as reconstructed by that project. CC0 covers what its contributors wrote,
  not any rights of Metrowerks. `include/msl/fdlibm.h` carries
  Sun's notice (section 4).

### Written from the game's code, with tww's types and conventions

- `src/dolphin/card/CARDDelete.c`

tww has no such file. This one was written for this project from the game's machine code. Its types and conventions are those
of zeldaret/tww's headers and neighbouring files (CC0-1.0).

### Written with doldecomp/dolsdk2004 as a guide (no licence stated)

[doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004) reconstructs a later version of the SDK. These files
were written from the game's code, with that project's structure and names as an outline. It was read online by agents that
returned structure, signatures, summaries and short quotations. Its files were not downloaded. That project
states no licence (checked in December 2026).

- `src/dolphin/ax/` (10 files), `src/dolphin/axart/` (6), `src/dolphin/syn/` (9), `src/dolphin/seq/seq.c`,
  `src/dolphin/os/OSFont.c`
- `include/dolphin/ax.h`, `__ax.h`, `axart.h`, `syn.h`, `__syn.h`, `seq.h`

### The rest

`src/dolphin/mix/mix.c`, `exi/EXIUart.c`, `os/OSMutex.c`, `os/OSReboot.c`, `os/__check_pad3.c`, `mtx/quat.c`,
`mtx/psmtx.c`, `gx/GXStubs.c`, `tex/texPalette.c` and `include/dolphin/mix.h` were written from the game's code. Function and
field names follow the SDK's publicly known interface where one was known, and are inferred otherwise. In `quat.c`, one function that
the linker drops follows the public SDK reconstructions.

The code of `src/dolphin/axfx/` (6 files) was written from the game's code. Its type and field names (for example
`_SND_REVSTD_DELAYLINE`) can't be read from the game, so they follow some public SDK header or reconstruction. Which one was
not recorded: **UNCONFIRMED.** The names in `reverb_hi_4ch.c` are guesses.

### SN Systems' code

`src/libsn/` (12 files) is assembly source for the startup code, SN Systems' debugger stub and a few small library helpers. It
was written from the game's machine code, instruction by instruction, with this project's own comments. The C parts of SN's
library are in `src/game/` (0x801B3284 to 0x801B40E4, and the console and number helpers next to newlib). None of it is SN's
source code.

## 3. HVQM4 codec

The movie decoder in the game is a library by Hudson. [Tilka/hvqm4](https://github.com/Tilka/hvqm4) is a
reverse-engineered decoder for the same library.

- `src/hvqm4/` (35 files), `include/hvqm4_codec.h`, `include/hvqm4_helpers.h`, `include/hvqm4_streams.h`

The functions were written to compile to the game's bytes. Function names, most field names, the type definitions and
the set of small inline helpers follow Tilka's decoder, and in at least `fn_801F29C8.c` and `fn_801F09D8.c` so does the
order of the statements.

Tilka's README gives the licence as "LGPLv2 or later" and says that the code is based on the HVQM4 1.3/1.5 audio decoder by
hcs. The files above are published under the same licence, not under CC0. Each has a notice at the top, and the licence text is
in [LICENSES/LGPL-2.0.txt](LICENSES/LGPL-2.0.txt).

`include/hvqm4_audio.h` and `include/hvqm4_video.h` were written from the game's code. vgmstream's HVQM4
reader served as a reference for the container format. No copied code was found, but there was no copy to compare with.

## 4. Math library

The game's math library is newlib's, which is Sun's fdlibm with float versions added. Every file has Sun's notice, which is also
in [LICENSES/fdlibm.txt](LICENSES/fdlibm.txt):

> Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
> Developed at SunPro, a Sun Microsystems, Inc. business.
> Permission to use, copy, modify, and distribute this software is freely granted, provided that this notice is
> preserved.

- `src/game/`: `__ieee754_pow.c`, `__ieee754_sqrt.c`, `acosf.c`, `copysign.c`, `cosf.c`, `fabs.c`, `floor.c`, `fmod.c`,
  `powf.c`, `scalbn.c`, `sinf.c`, `sqrtf.c`, `tanf.c`, and `fn_` files `801B40E4`, `801B4340`, `801B503C`, `801B527C`,
  `801B5398`, `801B56C8`, `801B5A0C`, `801B5CF8`, `801B5F4C`, `801B6040`, `801B60EC`, `801B6450`, `801B6538`,
  `801B65E4`, `801B698C`, `801B7384`, `801B7C10`, `801B7CE8`, `801B7E04`, `801F59AC`, `801F6288`, `801F6518`
- `include/newlib_fdlibm.h`; `include/msl/fdlibm.h` (from zeldaret/tww, with a similar notice of 2004)

## 5. C library

Parts of newlib (about version 1.9/1.10), as SN Systems shipped and changed it. newlib is a collection under several
permissive licences.

- `src/game/`: `_localeconv_r.c`, `_mbtowc_r.c`, `_vfiprintf_r.c`, `_vfprintf_r.c`, `exit.c`, `localeconv.c`, `memchr.c`,
  `memcmp.c`, `memcpy.c`, `memmove.c`, `memset.c`, `printf.c`, `qsort.c`, `sprintf.c`, `strcmp.c`, `strcpy.c`, `strlen.c`,
  `strncmp.c`, `strncpy.c`, `tolower.c`, `vfprintf.c`, `vprintf.c`
- `include/newlib_stdio.h`

Each file points to [LICENSES/newlib.txt](LICENSES/newlib.txt). That is newlib's own list of its licences, as Debian's
`gcc-14-base` package reproduces it. The printf family, `newlib_stdio.h` and `qsort.c` come from Berkeley's C library
(section 1 of the list). By section 28, newlib files without a notice of their own are under Red Hat's BSD-style licence.

**UNCONFIRMED:** the exact notices that newlib's individual stdio files and `qsort.c` had in that version.

`fn_801B8CF4.c` (`strrev`) and `fn_801B8D40.c` (`ultoa`) are not in the list above, because they are probably SN Systems' own:
a current newlib has no `strrev`, and only SN's `ftoa` calls `ultoa`.

## 6. GCC runtime

From GCC 2.95.3, Copyright Free Software Foundation, GPL-2.0-or-later. The notices are in
[LICENSES/libgcc.txt](LICENSES/libgcc.txt), the licence is in [LICENSES/GPL-2.0.txt](LICENSES/GPL-2.0.txt).

- From `libgcc2.c`: `include/libgcc2_di.h`; `src/game/__ashldi3.c`, `__ashrdi3.c`, `__lshrdi3.c`, `__divdi3.c`, `__moddi3.c`,
  `__udivdi3.c`, `__umoddi3.c`, `__do_global_ctors.c`, `__main.c`. Its notice has an exception, which begins: "As a special
  exception, if you link this library with other files, some of which are compiled with GCC, to produce an executable, this
  library does not by itself cause the resulting executable to be covered by the GNU General Public License."
- From `longlong.h`: other parts of `include/libgcc2_di.h`. This header's notice has no such exception.
- From `va-ppc.h`: definitions in `include/newlib_stdarg.h`, marked as GPL version 2 or later like the rest of GCC.
  **UNCONFIRMED:** whether that header has a notice of its own.

## 7. Compiler patch

The math library needs a compiler that behaves a little differently from the one that built the game. The build makes
it from the copy of SN Systems' ProDG 3.8.1 that it has downloaded, whose `cc1.exe` is based on GCC 2.95.

- `tools/prodg_libm/libmcc.c` and `tools/prodg_libm/hooks.s` follow functions of GCC 2.95 (`jump.c`, `fold-const.c`,
  `expmed.c`, `flow.c`, `rs6000.md`): **GPL-2.0-or-later**. Both have a notice; the text is in
  [LICENSES/GPL-2.0.txt](LICENSES/GPL-2.0.txt).
- `tools/prodg_libm/code.txt` is those two files compiled, as hexadecimal text, under the same licence.
  `python3 tools/prodg_libm.py --rebuild` makes it again.
- `tools/prodg_libm.py` is the project's own. It holds addresses and 30 bytes of `cc1.exe`, which it checks before it
  changes the user's copy.

The changed compiler is made on the user's computer. It is not in this repository and should not be passed on.

## 8. ninja_syntax.py

`tools/ninja_syntax.py`, Copyright 2011 Google Inc., Apache License 2.0
([LICENSES/Apache-2.0.txt](LICENSES/Apache-2.0.txt)). The notice is in the file; it is the copy that dtk-template ships.

## Not included

- **Downloaded by the build:** decomp-toolkit, objdiff, wibo, sjiswrap, GNU binutils for PowerPC, and the CodeWarrior
  and ProDG compilers. They have their own licences.
- **Used by some tools if you install them:** m2c (GPL-3.0), decomp-permuter (MIT), Unicorn, a PowerPC GCC.
- **Read for how a compiler works, not copied:** GCC 2.95 (`tools/prodg_sched.py` and the ProDG documents restate some of
  its rules), doldecomp/mweppc, JackPriceBurns/mwcc and PrimeDecomp/mwcc-tools.
- **Followed, not copied:** the rules for quantised loads and stores in `equivalents/test_equivalents.py` are those of
  `runtime/cpu.cpp` in [gcn-recomp](https://github.com/ethannicholas/gcn-recomp) (MIT). The two were compared, and no copied
  code was found.

## The game and its libraries

*Viewtiful Joe* belongs to Capcom. The program also contains libraries by Nintendo, SN Systems, Hudson and Metrowerks.
This project has no connection with any of them.

The source here was reconstructed from that program. A few files also hold constant tables read from it: tables for
sound and character codes in `src/dolphin/`, and small tables and strings in `src/game/`.

The three programs for the sound processor (`axDspSlave`, `CardData` and `DSPInitCode`) are not in the repository. The build
reads them from the user's own `main.dol` (`extract` in `config/GVJE08/config.yml`) and writes them to
`build/GVJE08/include/dolphin/`.

You need your own copy of the game. The repository has no `main.dol`, no disc files and no game assets.

## What the CC0 dedication means here

- It covers the rights that the project's contributors have in their own text: the reconstructed source, names, comments,
  tools and documents.
- It gives no permission for anything that belongs to someone else, including the companies named above. CC0 says this
  itself, in section 4.
- It does not apply to the files in sections 3 to 8 that are under another licence, nor to the files in section 2 that are
  marked unconfirmed.

This page describes what is in the repository. It is not legal advice.
