#!/usr/bin/env python3
"""Print the constants in a .rodata address range of the original DOL.

  python3 tools/pool_dump.py 8020A354 8020A4C0

Uses the symbol sizes in symbols.txt: 4-byte symbols print as floats (with
their sign), doubles as `d...`, anything else as hex.
"""
import re
import struct
import sys

import game

if len(sys.argv) != 3: sys.exit(__doc__)

d = game.DOL.read_bytes()
offs=struct.unpack('>18I',d[0:72]); addrs=struct.unpack('>18I',d[72:144]); sizes=struct.unpack('>18I',d[144:216])
def rd(a,n):
    for o,ad,s in zip(offs,addrs,sizes):
        if ad<=a<ad+s: return d[o+a-ad:o+a-ad+n]
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
syms={}
for l in open(game.SYMBOLS):
    m=re.match(r'(\w+) = \.rodata:0x(\w+); // type:object size:0x(\w+)(.*)',l)
    if m and lo<=int(m.group(2),16)<hi: syms[int(m.group(2),16)]=(int(m.group(3),16),'double' in m.group(4))
out=[]
for a in sorted(syms):
    sz,dbl=syms[a]
    if dbl: out.append('%X=d%r'%(a&0xFFFF,struct.unpack('>d',rd(a,8))[0]))
    elif sz==4: out.append('%X=%.9g'%(a&0xFFFF,struct.unpack('>f',rd(a,4))[0]))
    else: out.append('%X=[%d]%s'%(a&0xFFFF,sz,rd(a,sz).hex()))
print('  '.join(out))
