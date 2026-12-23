#!/usr/bin/env python3
"""List address ranges where build/GVJE08/main.dol differs from the original (at most 16 in each segment)."""
import struct
import sys

import game

if len(sys.argv) > 1: sys.exit(__doc__)

def segs(p):
    d=open(p,'rb').read()
    offs=struct.unpack(">18I",d[0:0x48]); addrs=struct.unpack(">18I",d[0x48:0x90]); sizes=struct.unpack(">18I",d[0x90:0xD8])
    return {a:d[o:o+s] for o,a,s in zip(offs,addrs,sizes) if s}
a=segs(game.DOL); b=segs(game.BUILT / 'main.dol')
for addr in sorted(set(a)|set(b)):
    x,y=a.get(addr,b''),b.get(addr,b'')
    if len(x)!=len(y): print(f"segment {addr:08X} size {len(x):X} vs {len(y):X}")
    run=None; n=0
    for i in range(0,min(len(x),len(y)),4):
        if x[i:i+4]!=y[i:i+4]:
            if run is None: run=i
        elif run is not None:
            print(f"{addr+run:08X}-{addr+i:08X} orig {x[run:run+8].hex()} new {y[run:run+8].hex()}"); run=None; n+=1
            if n>15: break
    if run is not None: print(f"{addr+run:08X}-{addr+min(len(x),len(y)):08X} orig {x[run:run+8].hex()} new {y[run:run+8].hex()}")
