# Game function names and their evidence

The game shipped without symbols, so every name below is ours. Each one records the old
placeholder (the unit's file name keeps it: `src/game/fn_XXXXXXXX.c`) and the evidence.
"Runtime" means it was seen in the running game; "code" means it was read from the code.
Give a function a name only with evidence of this kind, and add it here.

| Name | Was | Evidence |
| --- | --- | --- |
| `StartupState` | `fn_800E19F0` | Runtime: the first game state `main` starts; picks `fn_800D868C` when `flags574 & 0x40000`, else `TitleState`. |
| `MoviePlaybackLoop` | `fn_800E4BE4` | Runtime: `main` stays in it while a movie plays, waiting one or two retraces a pass. |
| `MovieIsActive` | `fn_800E5070` | Code and runtime: returns 1 while movie slot 0's flag 1 is set; the intro movie plays while it does. |
| `UpdateVfxPowers` | `fn_800FC6E8` | Runtime and code: runs once a frame on the player; Slow, Mach Speed and Zoom start, stop, drain and refill the VFX gauge here (2 a frame, measured). |
| `TitleState` | `fn_8019D9AC` | Runtime: the whole title sequence (logo, movies, menus, CONFIG.) is this one state; the state switch is never called while it runs. |
| `TitleUpdate` | `fn_8019DA00` | Runtime and code: called once a frame by `TitleState`; runs the title mode handler from `lbl_8024A9DC[mode]`. |
| `TitleConfigScreen` | `fn_801A256C` | Runtime: title mode 12, runs every frame the OPTIONS > CONFIG. screen is up (hook). |
| `TitleConfigShowChoices` | `fn_801A3084` | Code: called every frame by `TitleConfigScreen` (its only caller); lights the highlighted row and the chosen option of each setting, sets the help-text piece and moves each row's cursor onto its choice. |

Fields named from the same evidence: `TitleConfigScreen`'s work fields (`keyConfig`,
`monaural`, `rumble`) and `UpdateVfxPowers`' gauge words (`vfxGauge` at work + 0xE0,
`vfxGaugeLength` at + 0xE2, `vfxReserve` at player + 0x112A, the last a guess from the code).
