# Landing many functions at once

These tools ran up to 24 agents side by side on this project. They work as well with people, or with one worker.

Each worker gets a **slot**, a private copy of the repository with its own build. Nothing reaches the main checkout except
through one command, `vj.py finish`. It refuses changes outside the allowed files and new assembly, merges the rest with what others
landed meanwhile, builds, compares the hash of `main.dol`, runs the unit audit and the strict check, and commits. If anything fails, it
puts everything back. A shared queue hands out the work.

| File | What it is |
|---|---|
| `vj.py` | Slots, queue and import. Run it without arguments for all commands and settings |
| `makequeue.py` | Writes the queue: every function not linked yet, largest first, small neighbours grouped |
| `remaining.py` | Lists the functions not linked yet, by size |
| `import_patch.sh` | Puts any other change (names, types, data) through the same checks and leaves it staged |
| `unlink.py` | Takes finished functions out again, so that there is something to try the tools on |
| `BRIEF.md` | The instructions every agent got |
| `wave.js` | Example: starts one agent per slot, then others that review the comments. A workflow script for Claude Code, not for Node |
| [`../gate.py`](../gate.py) | The checks themselves, also usable alone: `python3 tools/gate.py` |

## Try it

Every function here is linked, so take two out first. Do this in a copy of a **built** checkout (with its `build/` and `orig/` folders):

```sh
cp -a viewtiful-joe vj-try && cd vj-try
mkdir /tmp/answers && cp src/game/fn_800C4A34.c src/game/fn_800C5430.c /tmp/answers/
python3 tools/landing/unlink.py fn_800C4A34 fn_800C5430
python3 tools/gate.py                       # still the original main.dol: its own code fills the gap
git commit -am "Take two functions out"

python3 tools/landing/makequeue.py          # 1 tasks, 2 functions
python3 tools/landing/vj.py next 1          # makes slot 1 in ../vj-try-landing/slots/s1 and prints the work folder
cp /tmp/answers/*.c ../vj-try-landing/slots/s1/build/wip/work/      # instead of writing them
```

With a wrong number in one of them:

```
$ python3 tools/landing/vj.py check 1 build/wip/work/fn_800C4A34.c
fn_800C4A34 44 44 0.977
    replace ['li r3,256'] -> ['li r3,257']
$ python3 tools/landing/vj.py add 1 fn_800C4A34 build/wip/work/fn_800C4A34.c
REJECTED: strict check:
  fn_800C4A34: +0x48: instruction is 38600101, the original is 38600100
```

With the right sources:

```
$ python3 tools/landing/vj.py add 1 fn_800C4A34 build/wip/work/fn_800C4A34.c
game/fn_800C4A34.c:
	.text       start:0x800C4A34 end:0x800C4AE4
	.rodata     start:0x80200800 end:0x8020083C
ADDED fn_800C4A34 in game/fn_800C4A34.c in slot 1; main.dol: OK. Now run finish.
$ python3 tools/landing/vj.py add 1 fn_800C5430 build/wip/work/fn_800C5430.c
...
$ python3 tools/landing/vj.py finish 1 fn_800C4A34 fn_800C5430
LANDED fn_800C4A34 fn_800C5430 58ec8a6 unit game/fn_800C4A34.c; main.dol: OK; 4651 functions checked, 0 failed
$ python3 tools/landing/vj.py next 1
QUEUE EMPTY
```

Give up on a function with `vj.py park 1 FN "score, what differs"`. The draft and the note go to the next worker who gets it. After
four attempts it goes to `stuck.json`, for a person.

## Good to know

- **`import_patch.sh` runs `git reset --hard` in the main checkout** when a check fails. It first makes sure that the checkout is clean; don't
  remove that. If it is killed, the patch stays staged. `vj.py` resets only slots. In main it touches only the files of the
  landing, and refuses to start if `src/`, `include/`, `config/` or `configure.py` have uncommitted changes.
- **Never put a time limit around `finish`.** It waits for its turn. If it is killed all the same, the next `finish` or
  `vj.py recover` undoes what it left behind. That works from a journal, `build/landing.json`.
- `finish` commits with your git name and email. Without them it prints git's message and undoes the landing. `VJ_TRAILER` adds lines to the message, and `VJ_FORBID` refuses sources that contain certain words.
- `finish` refuses functions that are linked already, assembly units (`.s`), and functions outside `src/game/`. Use `import_patch.sh` for those.
- Only `src/game/*.c`, `include/`, `splits.txt`, `symbols.txt` and the `Object` lines of game units are imported. A change under `tools/`
  or elsewhere in `config/` is refused; one in `docs/` is ignored.
- The gate protects against mistakes, not against a worker who wants to cheat: every worker can write to the main checkout.
- Don't delete the slots or the state folder (`<main>-landing`) while workers run. A slot takes about 170 MB; the compilers are shared.
- Linux only (`/proc`, `flock`, idle scheduling).

## Staying out of the way

`vj.py` runs at idle priority (an import at low priority, because others wait for it), builds in at most three slots at once, and gives every
process 6 GB of address space. A compiler that has done nothing for a minute counts as frozen. It is killed and the build run again. One that takes over
five minutes is killed for good.

The run also had a watcher script, which is not included because it was fitted to one computer. What it did:

- fewer CPU cores for the run while other programs were busy or the CPU was hot, and more again after five quiet minutes;
- stopped (not killed) all of the run's processes while memory or disk space was low, or while a file named `PAUSE` existed;
- set the number of workers every five minutes from the load: down quickly, up by two.

For the last one, let `VJ_WORKERS` name a file with a number in it. A script of yours can change it during a run. If you write such a watcher, make it
choose processes by the slots folder, and check that setting twice: it stops whatever runs there.

## For another game

- Set `tools/game.py` first: the name of the config folder, the address range of the game's own code (`GAME_CODE`), and the place in
  `configure.py` where new units go (`GAME_ANCHOR`). The hash comes from `build.sha1` in the config folder.
- `vj.py` expects game code in `src/game/`. If yours is elsewhere, change the patterns with `game/` in `objs`, `request` and `plan`, and the
  unit name in `add`.
- It needs `strict_check.py`, `audit_units.py`, `hand_check.py` and `show_asm.py`.
