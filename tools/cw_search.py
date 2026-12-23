#!/usr/bin/env python3
"""Best-first search over source edits for HVQM4 codec drafts, compiling with CodeWarrior.

  python3 tools/cw_search.py [--seconds N] [--budget N] [--workers N] FILE.c [FILE.c ...]

The CodeWarrior counterpart of tools/match_search.py, using the same source edits. A draft is named after
its function, like tools/cw_check.py. Matches go to build/wip/cw/FN.c, and the best attempt that isn't a match to
build/wip/cw/best/FN.c. Run it under a memory cap (`ulimit -v 6000000`).

Its general edits don't preserve meaning, so a good score can come from wrong code: compare the result with your draft, and
don't copy from a best attempt without reading it. A true match is safe, because the instructions then equal the original's.
--safe limits it to declaration and statement order. --declarations limits it to declaration order, which keeps the
structure fixed: use it once `cw_check.py --shape` is clean, when only register numbering is left.
"""
import argparse
import heapq
import os
import random
import re
import shutil
import subprocess
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

import cw_check
import decomp
import game
import match_search as search
import strict_check

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/wip/cw"


DECLARATION = re.compile(r"^\s+(?:const\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+)[A-Za-z_]\w*(?:\[[^\]]*\])?;$")


def declaration_moves(text):
    """Swap two declarations in the same run: CodeWarrior numbers registers partly by declaration order."""
    lines = text.split("\n")
    moves = []
    i = 0
    while i < len(lines):
        j = i
        while j < len(lines) and DECLARATION.match(lines[j]) and "return" not in lines[j]:
            j += 1
        for a in range(i, j):
            for b in range(a + 1, j):
                swapped = list(lines)
                swapped[a], swapped[b] = swapped[b], swapped[a]
                moves.append("\n".join(swapped))
        i = max(j, i + 1)
    return moves


def split_initializers(text):
    """Turn each run of `type name = value;` into declarations followed by assignments, keeping their order."""
    lines = text.split("\n")
    pattern = re.compile(r"^(\s+)((?:const\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+))([A-Za-z_]\w*) = (.*);$")
    moves = []
    i = 0
    while i < len(lines):
        end = i
        while end < len(lines) and (DECLARATION.match(lines[end]) or pattern.match(lines[end])):
            end += 1
        run = lines[i:end]
        if any(pattern.match(line) for line in run):
            declarations, assignments = [], []
            for line in run:
                m = pattern.match(line)
                if m:
                    declarations.append(f"{m.group(1)}{m.group(2)}{m.group(3)};")
                    assignments.append(f"{m.group(1)}{m.group(3)} = {m.group(4)};")
                else:
                    declarations.append(line)
            moves.append("\n".join(lines[:i] + declarations + assignments + lines[end:]))
        i = max(end, i + 1)
    return moves


def edits(text, fn, asm, want, late, rng):
    """Declaration edits first, because they're cheap and decide register numbering, then the general edits."""
    own = declaration_moves(text) + split_initializers(text)
    rng.shuffle(own)
    general = search.neighbors(text, fn, asm, want, late, rng)
    return [item for pair in zip(own, general) for item in pair] + own[len(general):] + general[len(own):]


def safe_edits(text, fn, rng):
    """Declaration order and statement swaps. Swaps can still cross a dependency, so check what it produces."""
    moves = declaration_moves(text) + split_initializers(text)
    try:
        moves += list(search.order_moves(text, fn))
    except Exception:
        pass
    rng.shuffle(moves)
    return moves


def compile_cw(fn, text, directory):
    """Normalized instructions of fn with local branch distances, or None if it doesn't compile."""
    source, obj = f"{directory}/{fn}.c", f"{directory}/out.o"
    with open(source, "w") as f:
        f.write(text)
    if os.path.exists(obj):
        os.remove(obj)
    command = [ROOT / "build/tools/wibo", ROOT / "build/compilers" / game.CODEC_COMPILER / "mwcceppc.exe", *cw_check.FLAGS,
               "-i", ROOT / "include", "-i", game.BUILT / "include", "-c", source, "-o", obj]
    decomp.run_compiler(command, cwd=directory)
    if not os.path.exists(obj):
        return None
    dump = subprocess.run([decomp.OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout
    found, current, start = [], False, 0
    for line in dump.splitlines():
        if m := re.match(r"^([0-9a-f]+) <(\S+)>:", line):
            current = m.group(2) == fn
            start = int(m.group(1), 16)
        elif current and (m := re.match(r"^\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)):
            found.append([m.group(2).split("#")[0].split("<")[0].strip(), False, int(m.group(1), 16), None])
            if local := re.search(r"<\S+?\+0x([0-9a-f]+)>", m.group(2)):
                found[-1][3] = start + int(local.group(1), 16)
        elif current and "R_PPC" in line and found:
            found[-1][1] = True
            found[-1][3] = None
    return [search.with_distance(decomp.norm(i, r), None if t is None else t - at) for i, r, at, t in found]


def run(job):
    path, budget, seconds, mode = job
    fn = decomp.function_name(path)
    asm = decomp.function_asm(fn)
    want = search.wanted(asm, fn, strict_check.symbols().by_name[fn][1])
    score = search.Scorer(want)
    rng = random.Random(fn)
    directory = tempfile.mkdtemp(prefix="vjcws", dir="/dev/shm")
    seen = {}
    compiles = 0
    deadline = time.time() + seconds

    def evaluate(text):
        nonlocal compiles
        if text not in seen:
            compiles += 1
            seen[text] = score(compile_cw(fn, text, directory))
        return seen[text]

    try:
        seed = Path(path).read_text()
        best_text, best = seed, evaluate(seed)
        heap = [(-best, 0, seed, None)]
        counter = 0
        while heap and compiles < budget and time.time() < deadline and best < 2.0:
            neg, _, text, pending = heapq.heappop(heap)
            value = -neg
            if pending is None:
                try:
                    if mode == "declarations":
                        make = declaration_moves(text) + split_initializers(text)
                        rng.shuffle(make)
                    elif mode == "safe":
                        make = safe_edits(text, fn, rng)
                    else:
                        make = edits(text, fn, asm, want, value > 0.8, rng)
                    pending = [t for t in make if t and t not in seen]
                except Exception:
                    pending = []
                pending.reverse()
            improved = False
            while pending and compiles < budget and time.time() < deadline:
                candidate = pending.pop()
                if candidate in seen:
                    continue
                result = evaluate(candidate)
                if result > best:
                    best_text, best = candidate, result
                if result >= 2.0:
                    break
                if result > value:
                    counter += 1
                    heapq.heappush(heap, (-result, counter, candidate, None))
                    improved = True
                    break
                if result >= value - 0.005 and result >= 0:
                    counter += 1
                    heapq.heappush(heap, (-(result - 0.01), counter, candidate, None))
            if pending and improved:
                counter += 1
                heapq.heappush(heap, (-value, counter, text, pending))
            if len(heap) > 400:
                heap = heapq.nsmallest(200, heap)
                heapq.heapify(heap)
        return fn, best_text, best, compiles
    finally:
        shutil.rmtree(directory, ignore_errors=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("files", nargs="+")
    parser.add_argument("--seconds", type=int, default=120)
    parser.add_argument("--budget", type=int, default=20000)
    parser.add_argument("--workers", type=int, default=1)
    parser.add_argument("--safe", action="store_true", help="only reorder declarations and independent statements")
    parser.add_argument("--declarations", action="store_true", help="only reorder declarations, which keeps the structure fixed")
    args = parser.parse_args()
    (OUT / "best").mkdir(parents=True, exist_ok=True)
    with ProcessPoolExecutor(max_workers=args.workers) as pool:
        mode = "declarations" if args.declarations else "safe" if args.safe else "all"
        jobs = [pool.submit(run, (path, args.budget, args.seconds, mode)) for path in args.files]
        for job in as_completed(jobs):
            try:
                fn, text, value, compiles = job.result()
            except decomp.CompilerHung as error:
                print(error, flush=True)
                continue
            if value >= 2.0:
                (OUT / f"{fn}.c").write_text(text)
                print(f"{fn} MATCH after {compiles} tries", flush=True)
            else:
                (OUT / "best" / f"{fn}.c").write_text(text)
                print(f"{fn} {value:.4f} after {compiles} tries", flush=True)


if __name__ == "__main__":
    main()
