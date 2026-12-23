#!/usr/bin/env python3
"""Take finished functions out of a checkout again, so that there is something to land. For trying these tools on a copy.

  python3 tools/landing/unlink.py fn_XXXXXXXX [...]

Removes the whole unit that holds each function: its source, its block in splits.txt and its line in configure.py. The
build then takes that code from the original again, so main.dol stays the same. Build and commit afterwards.
"""
import re, sys
from pathlib import Path
from vj import CF, MAIN, RUN, SP, Reject, blocks, changes, covered


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith('-'):
        sys.exit(__doc__)
    if RUN.exists():
        sys.exit('this is a slot; run it in the copy you try things in')
    if changes():
        sys.exit(f'{MAIN} has uncommitted changes')
    for fn in sys.argv[1:]:
        try:
            unit = covered(MAIN, fn)[0]
        except Reject as error:
            print(error); continue
        if not unit or not unit.startswith('game/'):
            print(f'{fn}: not in a linked game unit'); continue
        head, units = blocks((MAIN / SP).read_text()); del units[unit]
        (MAIN / SP).write_text(head + '\n\n' + '\n\n'.join(units.values()) + '\n')
        conf = (MAIN / CF).read_text()
        (MAIN / CF).write_text(re.sub(rf'(?m)^ +Object\([^"\n]*"{re.escape(unit)}".*\n', '', conf))
        (MAIN / 'src' / unit).unlink()
        print(f'{fn}: removed {unit}')


if __name__ == '__main__':
    main()
