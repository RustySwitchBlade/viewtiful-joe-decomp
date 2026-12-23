#!/usr/bin/env python3
"""The game's functions that are not linked yet, from the last build of the main checkout.

  python3 tools/landing/remaining.py              how many are left, by size
  python3 tools/landing/remaining.py MIN [MAX]    name:size of those from MIN up to (not including) MAX bytes, largest first
"""
import json, re, sys
from vj import MAIN, SY, game, gate


def remaining():
    """[(size, name, address)], largest first"""
    at = {m[1]: int(m[2], 16) for m in re.finditer(r'(?m)^(\S+) = \.(?:text|init):0x([0-9A-F]+); // type:function', (MAIN / SY).read_text())}
    report = json.loads((MAIN / f'build/{gate.VERSION}/report.json').read_text())
    left = [(int(f['size']), f['name'], at[f['name']]) for u in report['units'] if u.get('metadata', {}).get('auto_generated')
            for f in u.get('functions', []) if at.get(f['name']) in range(*game.GAME_CODE)]
    return sorted(left, key=lambda x: (-x[0], x[2]))


def main():
    if len(sys.argv) > 3 or not all(x.isdigit() for x in sys.argv[1:]):
        sys.exit(__doc__)
    left = remaining()
    if len(sys.argv) > 1:
        lo, hi = int(sys.argv[1]), int(sys.argv[2]) if len(sys.argv) > 2 else 1 << 30
        for size, name, _ in left:
            if lo <= size < hi:
                print(f'{name}:{size}')
        return
    for lo, hi in ((1500, 1 << 30), (1000, 1500), (600, 1000), (400, 600), (200, 400), (0, 200)):
        sizes = [x[0] for x in left if lo <= x[0] < hi]
        print(f'{lo}+ bytes: {len(sizes)} functions, {sum(sizes)} bytes')
    print(f'total: {len(left)} functions, {sum(x[0] for x in left)} bytes')


if __name__ == '__main__':
    main()
