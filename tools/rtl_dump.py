#!/usr/bin/env python3
"""Compile one C file with the ProDG cc1 and extra flags, next to the source.

  python3 tools/rtl_dump.py DIR/x.c -da

`-da` writes every RTL dump beside the file: x.i.sched and x.i.sched2 show the
per-cycle schedule and ready lists, x.i.lreg and x.i.greg the register
allocation, x.i.cse/x.i.gcse the common-subexpression passes. Copy the draft
into a scratch directory first; the dumps are large.
"""
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import decomp, match_search as ms
if len(sys.argv)<2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
src=sys.argv[1]; d=os.path.dirname(os.path.abspath(src)); base=os.path.splitext(os.path.basename(src))[0]
open(f"{d}/{base}.i","w").write(ms.flatten(open(src).read()))
r=decomp.run_compiler([ms.WIBO,ms.CC1,"-O2","-quiet",*sys.argv[2:],f"{base}.i","-o",f"{base}.s"],env=ms.ENV,cwd=d)
print(r.returncode,r.stderr[-2000:])
