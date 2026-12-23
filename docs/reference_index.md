# External reference index

One place to find what each external project is authoritative for, where it is used
in this repo, and its license. Verified 2026-11-03. For SDK build stamps specifically
see [`sdk_stamp_index.md`](sdk_stamp_index.md); for the ProDG toolchain see
[`prodg_toolchain.md`](prodg_toolchain.md).

## Rules

- Prefer the **exact build** first; fall back to nearest dates only when no exact
  source exists (see the stamp index).
- Never commit game data. Reference source is fine; disc images and DOLs are not.
- Check the upstream licence before you copy anything, and credit the source.

## Decompilation references

| Reference | URL | Authoritative for | Used in | License |
|---|---|---|---|---|
| zeldaret/tww | github.com/zeldaret/tww | Dolphin SDK 2002–2003 sources and headers; **exact Sep 5 2002 build for AI/AR/ARQ/CARD/DSP/PAD/SI/VI**; THP player inline in `src/d/actor/d_a_movie_player.cpp`; Metrowerks `include/msl` headers | `src/dolphin/*` (adapted, largely verbatim), `configure.py` `cflags_dolphin`, `docs/movie_mvpl_mapping.md` | CC0-1.0 |
| zeldaret/tp | github.com/zeldaret/tp | THP player inline, same shape reference as tww | `docs/movie_mvpl_mapping.md` | CC0-1.0 |
| doldecomp/melee | github.com/doldecomp/melee | `libs/dolphin/src/dolphin/thp/THPDec.c`, `src/melee/lb/lbmthp.c` (streaming THP player with a read ring) | `docs/movie_mvpl_mapping.md` | check upstream |
| 1superchip/ty-decomp | github.com/1superchip/ty-decomp | THP player headers and struct layouts (`THPPlayer.h`, `THPRead.h`, `THPBuffer.h`) | `docs/movie_mvpl_mapping.md` | CC0-1.0 |
| doldecomp/mkdd | github.com/doldecomp/mkdd | EXIBios Apr 17 2003 (closest above VJ's Mar 11 2003); THP lib Aug 27 2002 (`libs/dolphin/thp/THPDec.c`, `THPAudio.c`; headers `include/Kaneshige/THP/`); SDK stamps Apr/Jul 2003 as upper bounds | SDK EXI work; `docs/sdk_stamp_index.md` | CC0-1.0 |
| Skies of Arcadia Legends | github.com/ogdanimal/SkiesOfArcadiaLegends-Decomp | **Exact DVD Oct 29 2002 09:56:49** build (version-gated in `extern/sdk/dolphin/dvd/`); Sep 5 2002 group; Nov 2002 EXI/GX/OS; THP Aug 27 2002 | `docs/sdk_stamp_index.md` | CC0-1.0 |
| projectPiki/pikmin, pikmin2 | github.com/projectPiki/pikmin, /pikmin2 | Pikmin 2 vendors a 2003–2004 SDK (`src/Dolphin`); Pikmin 1 vendors none | `docs/sdk_stamp_index.md` (no exact VJ stamps) | check upstream |
| doldecomp/sms | github.com/doldecomp/sms | Super Mario Sunshine decomp; does not vendor the Dolphin SDK (only TRK/OdemuExi2) | none for VJ | check upstream |
| SomeJakeGuy/lm-decomp | github.com/SomeJakeGuy/lm-decomp | Luigi's Mansion decomp; does not vendor the Dolphin SDK | none for VJ | check upstream |
| yannicksuter/smstrikers-decomp | github.com/yannicksuter/smstrikers-decomp | Super Mario Strikers decomp; SDK is Apr 2004 / Apr 17 2003 / Nov 2003 | no exact VJ stamps | check upstream |
| PrimeDecomp | git.axiodl.com/AxioDL/prime (mirror: github.com/jpburnett/prime) | Second independent decompilation of the **Sep 5 2002** SDK; `card/CARDDelete.c`, `card/CARDRename.c` (absent from tww) | `docs/sdk_stamp_index.md` | not confirmed |
| doldecomp/dolsdk2001-dec | github.com/doldecomp/dolsdk2001-dec | Oldest full SDK snapshot below Sep 2002; fallback for pre-Sep-2002 libs | SDK work; stamp index | check upstream |
| doldecomp/dolsdk2001 | github.com/doldecomp/dolsdk2001 | Base 2001 SDK snapshot (same role as above) | SDK work | check upstream |
| doldecomp/dolsdk2004 | github.com/doldecomp/dolsdk2004 | A later (2004) version of the SDK: structure and names of AX, AXART, SYN, SEQ and `OSFont.c`, which were then written from the game's code | `src/dolphin/ax/`, `axart/`, `syn/`, `seq/`, `os/OSFont.c` | to be confirmed, see `THIRD_PARTY.md` |
| doldecomp/mweppc | github.com/doldecomp/mweppc | How CodeWarrior's register allocator works | `docs/TECHNIQUES.md` | check upstream |
| JackPriceBurns/mwcc | github.com/JackPriceBurns/mwcc | The same, for CodeWarrior 1.2.5 | `docs/TECHNIQUES.md` | check upstream |
| vgmstream | github.com/vgmstream/vgmstream | HVQM4 container/header/audio parsing (`src/meta/hvqm4.c`, `coding_HVQM4_IMA`, `layout_blocked_hvqm4`) | `docs/movie_mvpl_mapping.md`, HVQM4 work | custom (NOASSERTION) |
| h4m_audio_decode (hcs/Nisto) | credited in vgmstream's HVQM4 header comments | HVQM4 IMA audio decoder reference | `docs/hvqm4_audio.md` | unknown |
| Tilka/hvqm4 | github.com/Tilka/hvqm4 | Hudson HVQM4 1.3/1.5 (`*.h4m`) video decoder implementation | used for the movie codec: names most functions and structs, and is the best guide to what each one does. This build's state is larger (`docs/hvqm4_decode.md`) | LGPL-2.0-or-later (stated in its README) |
| Nintendo THP Library manual | archive.org ("Nintendo GameCube THP Library") | THP player API, thread/buffer model | `docs/movie_mvpl_mapping.md` | documentation only |

## Build and verification tooling

| Tool | URL | Role | License |
|---|---|---|---|
| encounter/dtk-template | github.com/encounter/dtk-template | project scaffold, `configure.py`/`tools/project.py` build rules | CC0-1.0 |
| encounter/decomp-toolkit | github.com/encounter/decomp-toolkit | `dtk`: splits, ELF/DOL tooling, shasum | check upstream |
| encounter/objdiff | github.com/encounter/objdiff | instruction diff UI/CLI | check upstream |
| decompals/wibo | github.com/decompals/wibo | runs 32-bit Windows compilers (MWCC, ProDG, mwld) on Linux | check upstream |
| encounter/gc-wii-binutils | github.com/encounter/gc-wii-binutils | GNU `powerpc-eabi-as`/`objdump` | check upstream |
| encounter/sjiswrap | github.com/encounter/sjiswrap | UTF-8 → Shift JIS wrapper for MWCC | check upstream |
| decomp-permuter | github.com/simonlindholm/decomp-permuter | source permuter (put a copy in `build/tools/`, gitignored) | MIT |
| Unicorn | github.com/unicorn-engine/unicorn | executes original PowerPC bytes for behavioral checks (`tools/verify_hvqm4_audio.py`) | check upstream |
| native powerpc gcc-12 | Debian `gcc-12-powerpc-linux-gnu` package | `tools/ppc_emulation.py` executes candidate and original as 32-bit big-endian PPC | GPL-3.0 |

## Checked and not useful for SDK stamps (2026-11-03)

`zcanann/SFA-Decomp`, `ACreTeam/ac-decomp`, `FraGag/sadx_decomp`,
`SeanMott/KAR-Decomp`, `karamzov123/fzero-gx-decomp`, `doldecomp/melee`:
no exact source for VJ's DVD (Oct 29 2002) or AX/EXI/GX/OS (Feb–Mar 2003).
Details and per-repo results in [`sdk_stamp_index.md`](sdk_stamp_index.md).

## Notes

- The project's own license is CC0-1.0 (`LICENSE`); parts from other projects keep theirs (`THIRD_PARTY.md`, `LICENSES/`).
- `dolsdk2001-dec` is the closest full snapshot **below** the Sep 2002 group; it was
  the fallback before tww's exact stamps were identified.
- Behavioral verification tools prove behavior, not byte matching; only a full
  `ninja` + `dtk shasum` proves a match.
