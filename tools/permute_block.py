#!/usr/bin/env python3
"""Try every order of a marked run of statements in a hand draft.

  J=8 python3 tools/permute_block.py FILE.c TAG

The file name gives the function, linked or not. Put `/*TAG{*/` on the line
before the run and `/*}TAG*/` on the line after it, one statement per line. Prints the orders with the fewest differing
instructions (whole function) and the best order's text. Six statements is 720
compiles; do not mark more than seven. J is the number of compiles at a time.
"""
import difflib
import itertools
import os
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from multiprocessing import Pool
import decomp, match_search as search, strict_check
if len(sys.argv)<3: sys.exit(__doc__)
path=Path(sys.argv[1]).resolve(); fn=decomp.function_name(path); tag=sys.argv[2]
want=search.wanted(decomp.function_asm(fn),fn,strict_check.symbols().by_name[fn][1])
strip=lambda l:[re.sub(r'^(b\w*)\s+~-?\d+$',r'\1',x) for x in l]
w=strip(want)
text=path.read_text()
m=re.search(r"/\*%s\{\*/\n(.*?)\n[ \t]*/\*\}%s\*/"%(tag,tag),text,re.S)
if not m: sys.exit(f'{path.name} has no /*{tag}{{*/ and /*}}{tag}*/ lines')
lines=m.group(1).split("\n")
def score(order):
    body="\n".join(lines[i] for i in order)
    t=text[:m.start(1)]+body+text[m.end(1):]
    try: got=search.compile_fast(fn,t)
    except decomp.CompilerHung as error: print(order,error,file=sys.stderr); got=None  # Pool waits forever for a worker that dies
    if got is None: return (99999,order)
    g=strip(got)
    n=0
    for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,w,g,autojunk=False).get_opcodes():
        if tg!='equal': n+=max(i2-i1,j2-j1)
    return (n,order)
if __name__=='__main__':
    perms=list(itertools.permutations(range(len(lines))))
    with tempfile.TemporaryDirectory(prefix="vjperm",dir="/dev/shm") as scratch:
        with Pool(int(os.environ.get('J','4')),search.init_worker,(scratch,)) as p:
            res=sorted(p.imap_unordered(score,perms,chunksize=4))
    base=next(n for n,o in res if o==tuple(range(len(lines))))
    print('base',base,'perms',len(perms))
    for n,o in res[:6]:
        print(n,o); 
    print("\n".join(lines[i] for i in res[0][1]))
