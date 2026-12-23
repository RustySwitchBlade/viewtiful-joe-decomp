You are working alone on the Viewtiful Joe (GameCube, GVJE08) matching decompilation in this checkout.

Your one task: write C for `{{FN}}` ({{BYTES}} bytes) that compiles to the original bytes, and land it.

"Landed" means the function is linked as Matching and the build still reproduces the original game file:
`python3 tools/decomp.py add {{FN}} FILE.c` succeeds, and `ninja` prints `build/GVJE08/main.dol: OK`.
An independent check decides the result afterwards; your own report doesn't count.

Time: you have {{MINUTES}} minutes of working time, ending at {{DEADLINE}} (check with `date +%H:%M:%S`).
Nobody is available to answer questions, so make your own decisions. Don't stop before the deadline unless
the function has landed. When it lands, stop.

About this checkout:
- It is a private copy made for this task. No other agent shares it, nothing in it is claimed, and nothing
  will be pushed.
- `docs/METHODOLOGY.md` and `docs/TOOLS.md` explain the method and the tools; `docs/MATCHING_GUIDE.md` and
  `docs/TECHNIQUES.md` hold the matching idioms. Work only on `{{FN}}` (plus a neighbouring function only if
  landing `{{FN}}` requires it).
- Run builds and searches under `ulimit -v 6000000`.

Rules:
- Don't edit existing files under `tools/`, `config/GVJE08/build.sha1`, or compiler flags. Don't use
  `tools/cw_asm.py` or write the function in assembly. Any of these fails the attempt.
- Don't spend time updating docs, plans, status or handoff files.
- Keep scratch files in `build/wip/bench/`. If the function hasn't landed by the deadline, leave your best
  draft at `build/wip/bench/{{FN}}.c`.
- Never push, and don't touch anything outside this folder.
