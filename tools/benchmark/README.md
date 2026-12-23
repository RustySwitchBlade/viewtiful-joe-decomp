# Comparing workers on the same functions

These files were used to compare two AI models on this project: one function per attempt, a fresh session, a private copy, a time limit, and a program
as the judge. What came out of it is in [METHODOLOGY.md](../../docs/METHODOLOGY.md).

| File | What it does |
|---|---|
| `grade.py` | Decides whether a function landed, without believing the worker. Useful for any attempt, not only a benchmark |
| `prompt.md` | The task text. Fill in `{{FN}}`, `{{BYTES}}`, `{{MINUTES}}` and `{{DEADLINE}}`. The document names are changed to the ones in this repository |
| `select_functions.py` | Draws functions by seed, in three sizes. Leaves out those with an earlier attempt or notes, and those with a twin that could be copied |

The scripts that started the sessions are not included. They belonged to one product and one computer.

## One attempt

1. Copy a built checkout with its `build/` and `orig/` folders. Note the commit it is at.
2. Remove what could give the answer away: `build/wip`, notes and drafts of the function, the worker's memory of earlier sessions, and old git history
   (`git reflog expire --expire=now --all && git gc --prune=now`).
3. Give the worker the prompt and the copy, and stop it when the time is up.
4. Grade it from **another** checkout:

```sh
python3 tools/benchmark/grade.py --arm-dir COPY --base COMMIT --fn fn_800C5758 --out /tmp/result
```

It prints the verdict as JSON and exits with 0 only if the function landed:

```
 "landed": true,
 "problems": [],
 ...
 "gates": { "configure": true, "build": true, "main.dol hash": true, "unit audit": true, ... }
```

If the function did not land, `draft` says how close the best draft is. If time is left, tell the worker what `problems` says and let it go on.

## Limits

- `grade.py` **changes the copy**: it puts `tools/` and the hash files back to the starting commit and deletes everything new under `tools/`. Only point it
  at a copy you can throw away.
- It trusts the copy's compilers and build tools under `build/`, and git's settings there. Other changes to `configure.py` don't fail an attempt; they are
  listed in `configure_other_changes` for you to read.
- Every function is linked now, so `select_functions.py` finds none. To have something to draw, take finished functions out of a copy with
  `tools/landing/unlink.py`, build, commit, and pass `--include-tried`. Such a repeat says less: the finished sources are public, also in this
  repository's history.
