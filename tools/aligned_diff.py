#!/usr/bin/env python3
"""Aligned instruction diff for a hand draft, with context.

  python3 tools/aligned_diff.py FILE.c [CONTEXT]

The file name gives the function, linked or not (fn_80012345_v2.c tests fn_80012345). Branch
distances are ignored when aligning, so one inserted instruction does not turn
every later branch into a difference. `-` lines are the original, `+` the draft.
This only compares instructions; tools/hand_check.py gives the strict verdict.
"""
import difflib
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp, match_search as search, strict_check
if len(sys.argv)<2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
path=Path(sys.argv[1]).resolve(); fn=decomp.function_name(path)
ctx=int(sys.argv[2]) if len(sys.argv)>2 else 3
want=search.wanted(decomp.function_asm(fn),fn,strict_check.symbols().by_name[fn][1])
with tempfile.TemporaryDirectory(prefix="vjhand",dir="/dev/shm") as search.SCRATCH:
    got=search.compile_fast(fn,path.read_text())
if got is None: print('compile fail'); sys.exit(1)
strip=lambda l:[re.sub(r'^(b\w*)\s+~-?\d+$',r'\1',x) for x in l]
w,g=strip(want),strip(got)
sm=difflib.SequenceMatcher(None,w,g,autojunk=False)
n=0
for grp in sm.get_grouped_opcodes(ctx):
    print('@@ %d (0x%X)'%(grp[0][1],int(strict_check.symbols().by_name[fn][1])+4*grp[0][1]))
    for tag,i1,i2,j1,j2 in grp:
        if tag=='equal':
            for x in want[i1:i2]: print('     '+x)
        else:
            n+=max(i2-i1,j2-j1)
            for x in want[i1:i2]: print('   - '+x)
            for x in got[j1:j2]: print('   + '+x)
print(len(want),len(got),'diff insns',n)
