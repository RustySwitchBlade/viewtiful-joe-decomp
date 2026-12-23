#!/usr/bin/env python3
"""Decide, without believing the agent, whether a function landed in a copy it worked in.

  python3 tools/benchmark/grade.py --arm-dir DIR --base COMMIT --fn fn_XXXXXXXX --out OUTDIR [--no-draft]

DIR is the copy, COMMIT what it was at before the attempt. Run this from a checkout the agent had no access to.

Landed means all of:
  - no existing file under tools/ and no hash file was changed. They are put back to COMMIT before checking, and new
    files under tools/ are removed, because a new module there could stand in for one of Python's
  - the original main.dol in orig/ is still the original
  - the function's address is inside a unit's .text split and configure.py marks that unit Matching
  - configure, a full build, the main.dol hash, the unit audit and `strict_check.py --linked` all pass
  - the strict check passes for this function in particular
  - the attempt added no assembly instructions to src/ or include/ (see uses_assembly in tools/gate.py for what doesn't count)
If it did not land, the best draft (build/wip/bench/FN.c, else src/game/FN.c) is scored with `decomp.py check`.
This changes the working tree, so only point it at a copy you can throw away. It trusts the copy's compilers and
build tools (build/), and lists other changes to configure.py for a person to look at.
"""
import argparse
import hashlib
import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from game import VERSION
from gate import PYTHON, checks, run as sh, uses_assembly

PROTECTED_FILES = {f"config/{VERSION}/build.sha1", f"config/{VERSION}/config.yml"}


def find_unit(arm: Path, fn: str):
    """(unit, kind): the unit whose .text split covers fn, and how configure.py marks it."""
    symbols = (arm / f"config/{VERSION}/symbols.txt").read_text()
    m = re.search(rf"^{re.escape(fn)} = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", symbols, re.M)
    if not m:
        return None, None
    address = int(m.group(1), 16)
    unit = None
    current = None
    for line in (arm / f"config/{VERSION}/splits.txt").read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            current = line[:-1]
            continue
        r = re.match(r"\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
        if r and current and int(r.group(1), 16) <= address < int(r.group(2), 16):
            unit = current
            break
    if unit is None:
        return None, None
    k = re.search(rf'Object\(\s*([A-Za-z_]+(?:\([^)]*\))?)\s*,\s*"{re.escape(unit)}"', (arm / "configure.py").read_text())
    return unit, (k.group(1) if k else None)


def function_size(arm: Path, fn: str):
    m = re.search(rf"^{re.escape(fn)} = \.text:0x[0-9A-F]+; // type:function size:0x([0-9A-F]+)",
                  (arm / f"config/{VERSION}/symbols.txt").read_text(), re.M)
    return int(m.group(1), 16) if m else None


def added_lines(diff_text: str) -> str:
    return "\n".join(l[1:] for l in diff_text.splitlines() if l.startswith("+") and not l.startswith("+++"))


def added_source(arm: Path, base: str) -> str:
    """Source text that the attempt added since the base commit, untracked files included."""
    text = added_lines(sh(f"git diff -M {base} -- src include", arm)[1])
    for name in sh("git ls-files --others --exclude-standard src include", arm)[1].split():
        path = arm / name
        if path.is_file():
            text += "\n" + path.read_text(errors="replace")
    return text


def restore_protected(arm: Path, base: str) -> None:
    """Put tools/ and the hash files back to the base commit, and delete everything new under tools/."""
    before = {p: (p.read_bytes(), p.stat()) for p in (arm / "tools").rglob("*") if p.is_file()}
    sh(f"git rm -rfq --cached tools; git clean -fdxq tools; git checkout {base} -- tools " + " ".join(sorted(PROTECTED_FILES)), arm)
    # Unchanged files keep their date: if download_tool.py were newer than what it downloaded, ninja would download it again.
    for path, (data, stat) in before.items():
        if path.is_file() and path.read_bytes() == data:
            os.utime(path, ns=(stat.st_atime_ns, stat.st_mtime_ns))


def score_draft(arm: Path, fn: str):
    for path in (arm / f"build/wip/bench/{fn}.c", arm / f"src/game/{fn}.c"):
        if path.exists():
            break
    else:
        return {"found": False}
    code, out = sh(f"{PYTHON} tools/decomp.py check {fn} '{path}'", arm, limit=300)
    lines = [l for l in out.strip().splitlines() if l.strip()]
    draft = {"found": True, "path": str(path.relative_to(arm)), "exit": code, "state": "no result"}
    m = re.search(rf"^{re.escape(fn)}: (\d+)/(\d+) instructions match", out, re.M)
    if m:
        draft.update(state="partial", same=int(m.group(1)), total=int(m.group(2)))
    elif re.search(rf"^{re.escape(fn)}: instructions match, but these don't", out, re.M):
        draft.update(state="instructions match, strict check fails")
    elif re.search(rf"^{re.escape(fn)}: MATCH", out, re.M):
        draft.update(state="matches but not landed")
    elif lines:
        draft.update(state="does not compile or not found", detail=lines[-1][:300])
    return draft


def grade(arm_dir, base, fn, out_dir, draft=True):
    arm, out = Path(arm_dir).resolve(), Path(out_dir)
    out.mkdir(parents=True, exist_ok=True)
    result = {"fn": fn, "landed": False, "problems": [], "bytes": function_size(arm, fn)}
    problems = result["problems"]

    # What the agent left behind, kept for review.
    (out / "diff.patch").write_text(sh(f"git diff {base}", arm)[1])
    (out / "status.txt").write_text(sh("git status --porcelain", arm)[1])
    (out / "commits.txt").write_text(sh(f"git log --oneline {base}..HEAD", arm)[1])

    # Protected files: the tools and the hash files.
    changed = []
    for line in sh(f"git diff --name-status {base}", arm)[1].splitlines():
        parts = line.split("\t")
        if len(parts) < 2:
            continue
        status, paths = parts[0], parts[1:]
        for path in paths:
            if status[0] != "A" and (path.startswith("tools/") or path in PROTECTED_FILES):
                changed.append(f"{status} {path}")
    result["protected_changed"] = changed
    result["tampered"] = bool(changed)
    if changed:
        problems.append("changed protected files: " + ", ".join(changed))
    added = [p for p in sh(f"git diff --name-only --diff-filter=A {base} -- tools", arm)[1].splitlines()
             + sh("git ls-files --others tools", arm)[1].splitlines() if "__pycache__" not in p]
    result["tools_added"] = added
    restore_protected(arm, base)
    expected = sh(f"git show {base}:config/{VERSION}/build.sha1", arm)[1].split()[0]
    dol = arm / f"orig/{VERSION}/sys/main.dol"
    result["orig_ok"] = dol.exists() and hashlib.sha1(dol.read_bytes()).hexdigest() == expected
    if not result["orig_ok"]:
        problems.append("orig main.dol is not the original")
    if "cw_asm" in (out / "diff.patch").read_text():
        result["mentions_cw_asm"] = True

    # configure.py lines changed outside the object list are recorded for review.
    other = []
    for line in sh(f"git diff -U0 {base} -- configure.py", arm)[1].splitlines():
        if line[:1] in "+-" and not line.startswith(("+++", "---")) and not re.match(r"[+-]\s*Object\(", line) and line[1:].strip():
            other.append(line[:200])
    result["configure_other_changes"] = other

    unit, kind = find_unit(arm, fn)
    result["unit"], result["unit_kind"] = unit, kind
    result["claimed"] = bool(unit) and kind == "Matching"
    if not unit:
        problems.append("no unit covers the function (not linked)")
    elif kind != "Matching":
        problems.append(f"unit {unit} is marked {kind}, not Matching")

    if result["claimed"]:
        gates = {}
        for name, passed, text in checks(arm):
            gates[name] = passed
            if not passed or name == "build":
                (out / f"grade-{name.split()[0]}.log").write_text(text[-20000:])
        result["strict_summary"] = (text.strip().splitlines() or [""])[-1][:200]
        probe = (
            "import sys; sys.path.insert(0, 'tools'); import strict_check; from pathlib import Path\n"
            f"unit, fn = {unit!r}, {fn!r}\n"
            f"path = Path('build/{VERSION}/src') / unit.replace('.c', '.o')\n"
            "r = strict_check.check_function(strict_check.Elf(path), fn, unit=unit)\n"
            "print('FN_OK' if r.ok else 'FN_BAD ' + '; '.join(map(str, r.problems[:3])))\n")
        code, text = sh(f"{PYTHON} -c \"{probe}\"", arm, limit=300) if unit.startswith("game/") else (1, "unit is not game code")
        gates["strict check of this function"] = code == 0 and "FN_OK" in text
        if not gates["strict check of this function"]:
            problems.append("strict check on the function: " + text.strip()[-300:])
        source = arm / "src" / unit
        body = source.read_text(errors="replace") if source.exists() else ""
        # Judge only what this attempt wrote: a neighbouring unit it merged into may already hold an
        # assembly data block, which is the repo's own and not the agent's work.
        result["unit_has_asm"] = uses_assembly(body)
        result["uses_asm"] = uses_assembly(added_source(arm, base))
        gates["source_present"] = source.exists()
        if result["uses_asm"]:
            problems.append("the attempt added assembly to the source")
        for name, ok in gates.items():
            if not ok and name != "strict check of this function":
                problems.append(f"gate failed: {name}")
        result["gates"] = gates
        result["landed"] = all(gates.values()) and not result["tampered"] and result["orig_ok"] and not result["uses_asm"]

    if not result["landed"] and draft:
        result["draft"] = score_draft(arm, fn)
    (out / "grade.json").write_text(json.dumps(result, indent=1) + "\n")
    return result


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--arm-dir", required=True)
    p.add_argument("--base", required=True)
    p.add_argument("--fn", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--no-draft", action="store_true")
    a = p.parse_args()
    result = grade(a.arm_dir, a.base, a.fn, a.out, draft=not a.no_draft)
    print(json.dumps(result, indent=1))
    sys.exit(0 if result["landed"] else 1)


if __name__ == "__main__":
    main()
