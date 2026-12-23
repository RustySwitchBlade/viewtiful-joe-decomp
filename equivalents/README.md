# Readable equivalents (NOT part of the matching build)

Plain C that does what a few of the game's hand-written assembly functions do. It is here to explain them and for
ports to machines without the GameCube CPU's paired-single instructions.

**Nothing in this folder is compiled, linked or counted.** `configure.py`, `splits.txt` and the progress figures don't
know about it, and it can't produce the original bytes: the game's compiler (ProDG 3.8.1, and 3.5 and 3.7 too) has no
ps_madds0/1, can't use GQR6, can't write a GQR, and turns a float into a u8 only by way of the stack. 3.9.3 has
built-in functions for paired singles, but can't write a GQR either. In the matching build the functions below stay
assembly. The folder
is outside `src/` on purpose, because `tools/audit_units.py` expects every file there to be a unit of the game. Please
don't move it there or add it to `configure.py`.

| File | Stands for | In the matching build |
|---|---|---|
| `vertex_transform.c` | `fn_801A5588`, `fn_801A5590` | assembly source, `src/game/fn_801A5588.s` |
| `os_fastcast.h` | the SDK helpers `OSInitFastCast` and `OSf32tou8` | `include/os_fastcast.h`, inline assembly |

`python3 equivalents/test_equivalents.py` runs the original instructions, read from `orig/GVJE08/sys/main.dol`, in a small
interpreter and compares every result with this C, compiled by the host's `gcc`. It needs nothing from the build and
no other tool runs it. The interpreter's rules for quantised loads and stores follow those in
`runtime/cpu.cpp` of github.com/ethannicholas/gcn-recomp (MIT licence), without its code; they were not checked against a
console.
