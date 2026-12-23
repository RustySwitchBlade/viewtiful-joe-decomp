# Game source-file map (GVJE08)

What is known about the game's own translation units (TUs). The game code runs from
`0x80003480` to about `0x801B02AC` (ProDG / GCC 2.95). The libraries follow it. See the
region table below.

Only boundaries backed by evidence belong in `config/GVJE08/splits.txt`. Until a file's
extent is known, each decompiled function gets its own unit (e.g. `game/fn_8000AC3C.c`).

## Code regions

| Range | Compiler | Contents |
|---|---|---|
| `0x80003100`-`0x80003480` | hand-written assembly | `__start` / crt0 (`.init`), as assembly source in `src/libsn/crt0_start.s` and `crt0_registers.s`. The pad check `fn_800032B4` between them is C (CodeWarrior GC/1.2.5n, scheduling off; `src/dolphin/os/__check_pad3.c`) |
| `0x80003480`-`~0x801B02AC` | ProDG | Game code (~4550 functions). The vertex transform in it, `fn_801A5588` and `fn_801A5590`, is hand-written assembly (`src/game/fn_801A5588.s`) |
| `0x801B0340`-`0x801B3124` | hand-written assembly | SN Systems' debugger stub, as assembly source in `src/libsn/sn_stub_*.s` (`docs/sn_debugger_stub.md`). It is not Metrowerks' MetroTRK, though it exports `InitMetroTRK` and `EnableMetroTRKInterrupts` for the SDK. (`fn_801B02AC` and `fn_801B02C4` before it are ProDG-compiled) |
| `0x801B3124`-`0x801B3284` | mixed | `__cvt_fp2unsigned` (ProDG C); seven one-instruction branches that give CodeWarrior's 64-bit helper names (`__shr2u`, `__div2i`...) to libgcc (`src/libsn/sn_cw_int64_thunks.s`); `__va_arg` (CodeWarrior GC/1.2.5n, `src/Runtime.PPCEABI.H/__va_arg.c`); `fn_801B327C` |
| `0x801B3284`-`0x801B40E4` | ProDG, `-G0` | libsn: SN debugger/DVD support (uses OS interrupts, "Unknown DVD cmd"). C, except `fn_801B3C64` and `fn_801B3D04` (`src/libsn/sn_dsi_handler.s`). See "libsn is plain ProDG with `-G0`" in `TECHNIQUES.md` |
| `0x801B40E4`-`0x801B7E38`, `0x801F5620`-`0x801F673C` | `ProDG/3.8.1-libm` | Math library (newlib libm, 1.10 or older); complete. See "libm needs its own flags" in `TECHNIQUES.md` |
| `0x801B7E04`-`0x801BD618` | ProDG | newlib C library (`exit`, `memcpy`, `memset`, `strcmp`, `strlen`, `_vfprintf_r`, `_mbtowc_r`...) |
| `0x801BD618`-`0x801EF968` | CodeWarrior | Dolphin SDK, including the debugger driver through DBGEXIImm (see configure.py) |
| `0x801EF968`-`0x801F5554` | CodeWarrior GC/1.3.x, `-sdata 0` | Hudson HVQM4 decoder library: entropy and pixel helpers, video entries, audio decoder (`docs/hvqm4_decode.md`) |
| `0x801F5554`-`0x801F6B60` | ProDG | C library and GCC runtime (`memcmp`, `strncmp`, float/double helpers); the register save/restore helpers `__save_gpr`/`__restore_gpr` at the end are assembly (`src/libsn/sn_save_restore_gpr.s`) |

## Named files

Their `__FILE__` strings (`D:/NGC/redhot/prog/...`, project codename "redhot") are
referenced by these functions, so each lies inside the named file:

| File | Functions referencing its name |
|---|---|
| `aram.c` | (string present at `0x801F6BA0`, no reference found yet) |
| `main.c` | `0x800E1A78` |
| `main_sub.c` | `0x800E1DF4` |
| `movie.c` | `0x800E5CC8` |
| `mvpl_sub.c` | `0x800E8D88`, `0x800E8F20`, `0x800E900C` |
| `snd_seq2.cpp` | `0x801230C4`, `0x80123300`, `0x801235EC` (C++) |

## Forced boundaries

`tools/tu_finder.py` uses the fact that ProDG's GCC stores each distinct string literal
once per TU. When the same string appears twice, the two users are in different files.
Float/double literals are pooled per function, so they carry no TU information. Each
window below must contain at least one file boundary:

| First possible | Last possible | Functions in window |
|---|---|---|
| `0x8006D00C` | `0x80078220` | 157 |
| `0x800D5FC4` | `0x801118C4` | 899 |
| `0x80120484` | `0x801218F8` | 42 |
| `0x80121C04` | `0x80122374` | 15 |
| `0x80187638` | `0x8019E9A4` | 248 |

This is a lower bound: the game certainly has many more files. Code and data are packed
without per-file padding, so better evidence has to come from decompiling: shared static
helpers, file-local data, and matching .rodata/.data ranges.

## Related

The movie subsystem (`movie.c` / `mvpl_sub.c`) and the licensed HVQM4 codec are mapped in
`docs/movie_mvpl_mapping.md`, `docs/hvqm4_audio.md` and `docs/hvqm4_decode.md`.
`mvpl_sub.c` is a Nintendo MVPL (THP advanced player) port. The codec call chain
starts at `0x801EF968`; audio ends at `0x801F5554`. The former map omitted earlier
entropy/pixel helpers and included unrelated runtime/math routines after audio.
