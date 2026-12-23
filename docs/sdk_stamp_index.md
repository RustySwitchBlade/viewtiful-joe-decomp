# SDK stamp index: which public decomp has which build

Verified 2026-11-03 by grepping `<< Dolphin SDK - <lib>` version strings in the SDK
sources of public decomps. Shallow sparse clones only; no game data used.

All SDK units are linked now; "none" and "gap" below are about public references, not about this project's sources.

Purpose: answer "is there exact-build source for this VJ lib?" before adapting from
an older/newer decomp. Viewtiful Joe's stamps are in `orig/GVJE08/sys/main.dol`
(`grep -a 'Dolphin SDK'`).

## Matrix

| Lib | VJ stamp | Exact public source | Notes |
|---|---|---|---|
| AI | Sep 5 2002 05:34:25 | **tww**, PrimeDecomp | same build in both |
| AR | Sep 5 2002 05:34:27 | **tww**, PrimeDecomp | same |
| ARQ | Sep 5 2002 05:34:29 | **tww**, PrimeDecomp | same |
| CARD | Sep 5 2002 05:35:20 | **tww**, PrimeDecomp | PrimeDecomp adds `CARDDelete.c`, `CARDRename.c` (absent in tww) |
| DSP | Sep 5 2002 05:35:13 | **tww**, PrimeDecomp | same |
| PAD | Sep 5 2002 05:34:02 | **tww**, PrimeDecomp | same |
| SI | Sep 5 2002 05:33:08 | **tww**, PrimeDecomp | same |
| VI | Sep 5 2002 05:33:13 | **tww** | PrimeDecomp has no `vi.c`; VJ's file is byte-identical to tww's |
| DB | (no stamp) | tww, PrimeDecomp | same build group |
| DVD | Oct 29 2002 09:56:49 | **Skies of Arcadia Legends** | exact build (version-gated source) |
| AX | Mar 11 2003 11:19:39 | **none** | no AX source found in tww; not present in mkdd |
| EXI | Mar 11 2003 11:19:00 | **none** | below: SoA Nov 11 2002 05:21:45; above: mkdd Apr 17 2003 12:33:17 (already used) |
| GX | Feb  7 2003 04:01:13 | **none** | below: tww Sep 5 2002 05:33:28, SoA Nov 7 2002 05:47:57; mkdd has no GX source |
| OS | Mar 17 2003 04:20:41 | **none** | below: tww Sep 27 2002 14:02:03, SoA Nov 5 2002 12:52:29; above: mkdd Jul 23 2003 11:27:16 |

## What this corrects

The Sep 5 2002 group never needed a new reference: **tww is already the exact-build
decompilation** for all eight libs, and VJ's `src/dolphin/` is largely verbatim tww:

- identical: `ai/ai.c`, `ar/ar.c`, `db/db.c`, `dsp/dsp_debug.c`, `si/SIBios.c`,
  `si/SISamplingRate.c`, `vi/vi.c`, 8 of 10 card files
- locally edited: `ar/arq.c` (17 diff lines), `dsp/dsp.c` (45), `pad/Pad.c` (9),
  `card/CARDBlock.c`, `dsp/dsp_task.c` (VJ 354 lines vs tww 212 — VJ's is the
  verified one, do not "restore" it from tww)

So PrimeDecomp's is a **second independent decompilation of the same build**, useful for
cross-checking names and data placement and for its two extra CARD files — not a new SDK version.

The one genuine SDK gap this sweep did close is **DVD (Oct 29 2002 09:56:49)**:
Skies of Arcadia Legends (CC0-1.0) vendors that exact build in a version-gated
`extern/sdk/dolphin/dvd/` tree.

## Negative sweep (do not repeat)

| Repo | Result |
|---|---|
| `zcanann/SFA-Decomp` | full `src/dolphin` tree, but version strings stripped and no `vi.c` (only `vi/gpioexi.c`, `vi/i2c.c`) |
| `ACreTeam/ac-decomp` | SDK is **Apr 5 2004** — too new |
| `FraGag/sadx_decomp`, `SeanMott/KAR-Decomp`, `karamzov123/fzero-gx-decomp` | do not vendor SDK sources |
| `doldecomp/melee` | has `libs/dolphin/.../vi.c` but no version string in it |
| `ogdanimal/SkiesOfArcadiaLegends-Decomp` | **positive**: exact DVD Oct 29 2002 (CC0-1.0); other libs are Sep 5 2002 plus Nov 2002 EXI/GX/OS/THP |

DVD (Oct 29 2002) is now covered exactly by Skies of Arcadia Legends. No public exact
source is known for AX/EXI/GX/OS (Feb–Mar 2003). The Mar 2003 group is bracketed by
SoA/tww (Nov/Sep 2002) below and mkdd (Apr/Jul 2003) above.

## Bonus: THP for the movie subsystem

mkdd vendors a THP library dated **Aug 27 2002** at
`libs/dolphin/thp/THPAudio.c`, `THPDec.c` (headers under `include/Kaneshige/THP/`).
Skies of Arcadia Legends carries the same **Aug 27 2002** THP stamp. That is closer
in time to VJ's THP-derived player than tww/tp's inline player; worth consulting when
finishing `docs/movie_mvpl_mapping.md` work.

## Re-running

```sh
git clone --depth 1 --filter=blob:none --sparse <repo> <dir>
cd <dir> && git sparse-checkout set <sdk path>
grep -rh -o '<< Dolphin SDK - [A-Za-z0-9_]*[^>]*' . | sed 's/\\t/ /' | sort -u
```

SDK paths: tww `src/dolphin`, PrimeDecomp `src/Dolphin`, mkdd `libs/dolphin`,
SFA `src/dolphin`, AC `src/static/dolphin`, SoA `extern/sdk/dolphin`,
Pikmin 2 and Strikers `src/Dolphin`.

## Per-game sweep, 2026-11-03

Other GC decompilation projects, checked for SDK sources useful to VJ.
"none exact" means no library matches a VJ stamp; the closest dates are given.

| Game / repo | SDK source found | Result for VJ |
|---|---|---|
| Skies of Arcadia Legends (`ogdanimal/SkiesOfArcadiaLegends-Decomp`) | `extern/sdk/dolphin`, CC0-1.0 | **DVD Oct 29 2002 exact**; Sep 5 group; Nov 2002 EXI/GX/OS; THP Aug 27 2002 |
| Metroid Prime (`PrimeDecomp`) | `src/Dolphin` | Sep 5 2002 group exact; no VI |
| Super Smash Bros. Melee (`doldecomp/melee`) | `libs/dolphin`, version strings absent | No stamp evidence; THP already mined |
| Pikmin (`projectPiki/pikmin`) | no SDK vendored | Nothing |
| Pikmin 2 (`projectPiki/pikmin2`) | `src/Dolphin` | Apr 17 2003 (same as mkdd), Nov 2003, Jan 2004 — none exact |
| Super Mario Sunshine (`doldecomp/sms`) | no SDK vendored (only TRK/OdemuExi2) | Nothing |
| Luigi's Mansion (`SomeJakeGuy/lm-decomp`) | no SDK vendored (only TRK) | Nothing |
| Super Mario Strikers (`yannicksuter/smstrikers-decomp`) | `src/Dolphin` | Apr 2004 / Apr 17 2003 / Nov 2003 — none exact |
| Mario Party 4 | no public decomp repo found by search | Unchecked |
