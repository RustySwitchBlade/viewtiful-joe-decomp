#!/usr/bin/env python3
"""Pick the benchmark functions by seed, so nobody chooses them by hand.

  python3 tools/benchmark/select_functions.py --repo DIR --main MAIN_CHECKOUT --seed SEED --per-tier 8 --out sample.json

DIR is a built copy at the commit the attempts start from (its tools and build/GVJE08/asm are read).
MAIN_CHECKOUT is the checkout people work in; it is only read, to find functions somebody already tried. It can be DIR.

A function is a candidate when it is unlinked game code and
  - there is no sign of an earlier attempt in the main checkout: no file named for it under parked/, docs/
    or build/wip, and no mention of it in any note (docs/*.md, CLAUDE.md, or any non-C file under parked/,
    which covers the tables of search scores). A mention inside another function's C draft doesn't count:
    that is only a call to it. --include-tried skips this condition. And
  - no other function in the game has the same instruction shape (a twin is solved by copying).
Candidates are split into three size tiers and drawn with random.Random(SEED).
"""
import argparse
import collections
import json
import os
import random
import re
import subprocess
import sys
from pathlib import Path

TIERS = [("small", 351, 500), ("medium", 501, 1000), ("large", 1001, 2000)]
NAME = re.compile(rb"fn_80[0-9A-F]{6}")


def shape(line):
    line = re.sub(r"\b(fn|lbl)_[0-9A-F]+", "SYM", line)
    line = re.sub(r"\.L_[0-9A-F]+", "L", line)
    return re.sub(r"(?<![rf\w])-?0x[0-9a-f]+|(?<![rf\w])-?\d+", "N", line)


def named_files(root: Path):
    """Function names that appear in a file name under root."""
    found = set()
    for _, _, files in os.walk(root):
        for name in files:
            found.update(m.decode() for m in NAME.findall(name.encode()))
    return found


def mentioned(paths):
    """Function names that appear in the contents of these files."""
    found = set()
    for path in paths:
        try:
            if path.is_file() and path.stat().st_size <= 64 << 20:
                found.update(m.decode() for m in NAME.findall(path.read_bytes()))
        except OSError:
            pass
    return found


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--repo", required=True)
    p.add_argument("--main", required=True)
    p.add_argument("--seed", required=True)
    p.add_argument("--per-tier", type=int, default=8)
    p.add_argument("--out", required=True)
    p.add_argument("--include-tried", action="store_true", help="also functions with an earlier attempt or notes")
    a = p.parse_args()
    repo, main_repo = Path(a.repo).resolve(), Path(a.main).resolve()
    out_file = Path(a.out).resolve()
    os.chdir(repo)
    sys.path.insert(0, str(repo / "tools"))
    import autogen_game as auto
    import game
    import rank_unmatched

    base = subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()

    # Shapes of every function in the game, linked or not.
    shapes = collections.Counter()
    shape_of = {}
    for path in (game.BUILT / "asm").rglob("*.s"):
        text = path.read_text()
        for m in re.finditer(r"^\.fn (\S+),.*?^\.endfn \1$", text, re.S | re.M):
            if m.group(1) in shape_of:  # an old file of a function that moved to another unit
                continue
            key = tuple(shape(line) for line in auto.instructions(m.group(0) + "\n"))
            shapes[key] += 1
            shape_of[m.group(1)] = key

    parked, docs, wip = main_repo / "parked", main_repo / "docs", main_repo / "build/wip"
    tried = {
        "file named for it in parked/": named_files(parked),
        "file named for it in docs/": named_files(docs),
        "file named for it in build/wip": named_files(wip),
        "mentioned in docs/*.md or CLAUDE.md": mentioned(list(docs.rglob("*.md")) + [main_repo / "CLAUDE.md"]),
        "mentioned in a non-C file under parked/": mentioned(p for p in parked.rglob("*") if p.suffix not in (".c", ".h")),
    }
    any_tried = set() if a.include_tried else set().union(*tried.values())

    rows = rank_unmatched.rankings()
    counts = collections.Counter()
    tiers = {name: [] for name, _, _ in TIERS}
    for score, size, branches, backedges, calls, indirect, fn in rows:
        tier = next((name for name, lo, hi in TIERS if lo <= size <= hi), None)
        if tier is None:
            counts["outside size tiers"] += 1
            continue
        if not game.GAME_CODE[0] <= int(fn[3:], 16) < game.GAME_CODE[1]:
            counts["outside game code range"] += 1
            continue
        if fn in any_tried:
            counts["earlier attempt or notes"] += 1
            continue
        if shapes[shape_of.get(fn)] != 1:
            counts["has a twin"] += 1
            continue
        counts[f"candidates {tier}"] += 1
        tiers[tier].append({"fn": fn, "bytes": size, "score": score, "branches": branches,
                            "backedges": backedges, "calls": calls, "indirect": indirect})

    rng = random.Random(a.seed)
    sample = {}
    for name, _, _ in TIERS:
        pool = sorted(tiers[name], key=lambda r: r["fn"])
        sample[name] = rng.sample(pool, min(a.per_tier, len(pool)))
    pilot = sample["small"][:2] + sample["medium"][:1] + sample["large"][:1]
    out = {"seed": a.seed, "base": base, "tiers": [list(t) for t in TIERS], "unmatched": len(rows),
           "counts": dict(counts), "tried_by_source": {k: len(v) for k, v in tried.items()},
           "sample": sample, "pilot": pilot}
    out_file.write_text(json.dumps(out, indent=1) + "\n")
    print(json.dumps({k: out[k] for k in ("seed", "base", "unmatched", "counts", "tried_by_source")}, indent=1))
    for name in sample:
        print(name, " ".join(f"{r['fn']}({r['bytes']})" for r in sample[name]))
    print("pilot", " ".join(r["fn"] for r in pilot))


if __name__ == "__main__":
    main()
