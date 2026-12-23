#!/usr/bin/env python3
"""Write the queue for `vj.py next`: every function that is not linked yet, largest first. Functions under 600 bytes are
grouped with neighbours that are not linked either (up to 4 functions, 1500 bytes together, no more than 0x3000 apart).

  python3 tools/landing/makequeue.py [--force]    --force: also while slots still hold tasks of the old queue

Replaces the old queue. Drafts, notes and the list of functions given up (stuck.json) stay.
"""
import sys
from remaining import remaining
from vj import STATE, queue_file


def main():
    if sys.argv[1:] not in ([], ['--force']):
        sys.exit(__doc__)
    left = remaining()
    tasks = [{'fns': [name], 'size': size, 'tries': 0} for size, name, _ in left if size >= 600]
    single, group = len(tasks), []
    def close():
        if group:
            tasks.append({'fns': [x[1] for x in group], 'size': max(x[2] for x in group), 'tries': 0}); group.clear()
    for at, name, size in sorted((at, name, size) for size, name, at in left if size < 600):
        if group and (len(group) == 4 or sum(x[2] for x in group) + size > 1500 or at - group[-1][0] > 0x3000):
            close()
        group.append((at, name, size))
    close()
    tasks.sort(key=lambda x: -x['size'])
    STATE.mkdir(parents=True, exist_ok=True)
    with queue_file() as (queue, taken, stuck):
        if taken and '--force' not in sys.argv:
            sys.exit(f"slots {', '.join(taken)} still hold tasks; let them finish, or use --force")
        queue[:] = tasks; taken.clear()
    print(f"{len(tasks)} tasks, {len(left)} functions; {single} single, {len(tasks) - single} groups; written to {STATE / 'queue.json'}")


if __name__ == '__main__':
    main()
