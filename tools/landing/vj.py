#!/usr/bin/env python3
"""A private checkout ("slot") per worker, and a gated import of its result into the main checkout.

  vj.py next SLOT         take the next task from the queue and `start` it; prints the functions, or QUEUE EMPTY
  vj.py start SLOT FN [FN ...]  reset the slot to main's HEAD, build it, print where to work
  vj.py check SLOT F.c..  score each draft against the original, with tools/hand_check.py
  vj.py asm SLOT FN       write FN's original assembly to build/wip/work/FN.asm
  vj.py add SLOT FN F.c [OTHER_FN ...]
                          link FN in the slot from F.c: writes src/game, the splits block (with the data ranges the
                          strict check found) and the Object line, then builds. Name the other functions F.c also
                          holds to merge them into the same unit; their old units and files are removed.
  vj.py build SLOT        configure + ninja in the slot
  vj.py finish SLOT FN [FN ...]  check the slot's result and import it into main (built, hashed, strict-checked,
                          committed there; undone if anything fails). Landings that wait at the same time are
                          checked together. Prints LANDED or REJECTED.
  vj.py park SLOT FN [why]  give FN back to the queue (up to 4 attempts) and save the slot's draft and notes for it
  vj.py fixes FILE.json   apply comment fixes [{file, old, new}] to main, check, commit
  vj.py recover           undo a landing that was killed (the next `finish` does this too)

Settings are environment variables. The folders must be the same for every worker of a run.
  VJ_MAIN     the main checkout (default: the one this script is in). Only finish, fixes and recover write to it,
              under build/build.lock.
  VJ_STATE    queue, drafts and log of the run (default: a folder beside main, named like it with "-landing")
  VJ_SLOTS    the slots (default: VJ_STATE/slots); about 170 MB each
  VJ_QUEUE=0  leave the queue alone, to land one function by hand
  VJ_WORKERS  slots that may be at work at once: a number, or a file that holds it (default: no limit)
  VJ_BUILDS   slots that may build at once (default 3); VJ_JOBS: ninja's -j (default 6)
  VJ_CORES    CPU cores to use, such as 2,3,6 (default: all)
  VJ_TRAILER  last lines of each commit message (default: none)
  VJ_FORBID   regular expression that a landed source may not contain, in any case (default: none)
"""
import contextlib, fcntl, json, os, re, shlex, shutil, signal, subprocess, sys, tempfile, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
RUN = HERE.parents[1] / '.git/vj_run'   # only in a slot: which run it belongs to
if RUN.exists():
    os.environ.update(json.loads(RUN.read_text())['env'])
ENV = os.environ.get
MAIN = Path(ENV('VJ_MAIN') or HERE.parents[1]).resolve()
STATE = Path(ENV('VJ_STATE') or MAIN.with_name(MAIN.name + '-landing')).resolve()
SLOTS = Path(ENV('VJ_SLOTS') or STATE / 'slots').resolve()
sys.path.insert(0, str(HERE.parent))
import game, gate

SP, SY = (f'config/{gate.VERSION}/{x}.txt' for x in ('splits', 'symbols'))
CF = 'configure.py'
SHARED = ('config', CF, 'src', 'include')   # what a landing changes in main
TRAILER = f"\n\n{ENV('VJ_TRAILER')}" if ENV('VJ_TRAILER') else ''
JOURNAL = MAIN / 'build/landing.json'   # what the import under way is changing
QUEUE = MAIN / 'build/landing-queue'   # finished work waiting for main; whoever gets the lock lands all of it


class Reject(Exception):
    pass


def git(root, *a, check=True, env=None):
    r = subprocess.run(['git', *a], cwd=root, capture_output=True, text=True, env=env)
    if check and r.returncode:
        raise Reject(f"git {' '.join(a[:3])}: {r.stderr.strip()[-600:]}")
    return r.stdout


def write(path, text):
    """Write a file in one step, so that nobody reads half of it."""
    tmp = path.with_name(f'.{path.name}.tmp'); tmp.write_text(text); os.replace(tmp, path)


@contextlib.contextmanager
def lock(path):
    with open(path, 'w') as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


@contextlib.contextmanager
def build_turn():
    """At most VJ_BUILDS slot builds at once on this machine."""
    fs = [open(SLOTS / f'build.{i}.lock', 'w') for i in range(int(ENV('VJ_BUILDS') or 3))]
    try:
        while True:
            for f in fs:
                try:
                    fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
                except OSError:
                    continue
                yield
                return
            time.sleep(1)
    finally:
        for f in fs:
            f.close()


def slot(n):
    return SLOTS / f's{int(n)}'


def build(root):
    return gate.verify(root, only_build=True)


def python(*args):
    return shlex.join([sys.executable, *args])


def blocks(t):
    h, _, r = t.partition('\n\n')
    d = {}
    for b in r.strip().split('\n\n'):
        n = b.split(':\n', 1)[0].strip()
        if n in d:
            raise Reject(f'splits.txt: {n} appears twice')
        d[n] = b.strip('\n')
    return h, d


def rng(b, sec=r'\.text'):
    m = re.search(sec + r'\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', b)
    return (int(m[1], 16), int(m[2], 16)) if m else None


def objs(t):
    return {m[1]: m[0] for m in re.finditer(r'(?m)^ +Object\([^"\n]*"(game/[^"]+)".*$', t)}


def merge3(name, ours, base, theirs):
    """git merge-file on three texts"""
    with tempfile.TemporaryDirectory() as td:
        ps = []
        for k, x in (('ours', ours), ('base', base), ('theirs', theirs)):
            p = Path(td) / k
            p.write_text(x)
            ps.append(str(p))
        r = subprocess.run(['git', 'merge-file', '-p', *ps], capture_output=True, text=True)
        if r.returncode:
            raise Reject(f'{name} was changed in main by another landing and your change overlaps it. Run `start` again '
                         f'(your files under build/wip/work are kept), then redo the landing on the new version.')
        return r.stdout


def permit(n):
    """Wait until fewer than VJ_WORKERS other slots are at work."""
    limit = ENV('VJ_WORKERS')
    if not limit:
        return
    d = SLOTS / 'active'; d.mkdir(parents=True, exist_ok=True)
    end = time.time() + 540
    while time.time() < end:
        with lock(SLOTS / 'active.lock'):
            others = [p for p in d.iterdir() if p.name != str(int(n)) and time.time() - p.stat().st_mtime < 5400]
            if len(others) < int(limit if limit.isdigit() else Path(limit).read_text()):
                (d / str(int(n))).touch()
                return
        time.sleep(10)
    print('WAIT: the machine is busy and this worker is on hold. Nothing is wrong: run the same command again.')
    sys.exit(0)


def release(n):
    (SLOTS / 'active' / str(int(n))).unlink(missing_ok=True)


def create(s):
    """Copy main, with its build so that nothing has to be compiled again, but share the big read-only tools."""
    if not (MAIN / f'build/{gate.VERSION}/main.dol').exists():
        raise Reject(f'{MAIN} has not been built yet')
    linked = ('compilers', 'tools/native-gcc', 'tools/m2c', 'tools/decomp-permuter', 'tools/objdiff')
    skip = ('.git', 'build/wip', 'build/build.lock', 'build/landing.json', 'build/landing-queue', *(f'build/{x}' for x in linked))
    new = s.with_name(s.name + '.new')
    shutil.rmtree(new, ignore_errors=True); new.mkdir(parents=True)
    with lock(MAIN / 'build/build.lock'):   # not while an import is changing it
        out = subprocess.Popen(['tar', 'cf', '-', *(f'--exclude=./{x}' for x in skip), '.'], cwd=MAIN, stdout=subprocess.PIPE)
        subprocess.run(['tar', 'xf', '-'], cwd=new, stdin=out.stdout, check=True)
        if out.wait():
            raise Reject('copying the main checkout failed')
        git(SLOTS, 'clone', '-q', '--shared', '--no-checkout', str(MAIN), f'{new}/build/clone')
    shutil.move(new / 'build/clone/.git', new / '.git'); (new / 'build/clone').rmdir()
    for x in linked:
        if (MAIN / 'build' / x).exists():
            (new / 'build' / x).symlink_to(MAIN / 'build' / x)
    git(new, 'config', 'user.name', 'slot'); git(new, 'config', 'user.email', 'slot@localhost')
    git(new, 'config', 'gc.auto', '0')
    git(new, 'reset', '-q')   # fill the index without rewriting the files: new timestamps would rebuild everything
    write(new / '.git/vj_run', json.dumps({'tool': str(HERE), 'env': {'VJ_MAIN': str(MAIN), 'VJ_STATE': str(STATE), 'VJ_SLOTS': str(SLOTS)}}))
    new.rename(s)


def start(n, fn, *more):
    permit(n)
    s = slot(n)
    if not s.exists():
        create(s)
    head = git(MAIN, 'rev-parse', 'HEAD').strip()
    git(s, 'fetch', '-q', 'origin', 'HEAD')
    git(s, 'reset', '-q', '--hard', head)
    git(s, 'clean', '-qfd', 'src', 'include', 'config', 'tools', 'docs')
    (s / '.git/vj_base').write_text(head)
    work = s / 'build/wip/work'
    work.mkdir(parents=True, exist_ok=True)
    marker = work / 'FUNCTION'
    todo = [f for f in (fn, *more) if not covered(s, f)[0]]
    if not marker.exists() or marker.read_text().strip() != fn:
        shutil.rmtree(work); work.mkdir(parents=True)
        marker.write_text(fn + '\n')
        old = STATE / 'drafts' / fn
        if old.exists():
            shutil.copytree(old, work / 'earlier-attempt')
    with build_turn():
        ok, text = build(s)
    print(f'{fn}: slot {s} is at main {head[:8]}; {text}')
    if not ok:
        sys.exit(1)
    for f in (fn, *more):
        if f not in todo:
            print(f'NOTE: {f} is already linked in main.')
    if todo:
        asm(n, *todo)
        print('original assembly: ' + ', '.join(f'{work}/{f}.asm' for f in todo))
    print(f'work folder: {work}' + ('  (earlier-attempt/ holds a previous draft and notes)' if (work / 'earlier-attempt').exists() else ''))


def covered_in(splits, symbols, conf, fn):
    """(unit, kind) of the unit whose .text range holds fn, and how configure.py marks it"""
    m = re.search(rf'(?m)^{re.escape(fn)} = \.(?:text|init):0x([0-9A-F]+);', symbols)
    if not m:
        raise Reject(f'{fn}: not a function in symbols.txt')
    a = int(m[1], 16)
    for u, b in blocks(splits)[1].items():
        r = rng(b)
        if r and r[0] <= a < r[1]:
            line = re.search(rf'Object\(\s*(\w+)\s*,\s*"{re.escape(u)}"', conf)
            return u, line and line[1]
    return None, None


def covered(root, fn):
    return covered_in((root / SP).read_text(), (root / SY).read_text(), (root / CF).read_text(), fn)


def request(n, fns):
    """Check the slot's result and return everything needed to import it."""
    s = slot(n)
    base = (s / '.git/vj_base').read_text().strip()
    # what the worker changed, committed or not
    env = dict(os.environ, GIT_INDEX_FILE=str(s / '.git/vj_index'))
    git(s, 'read-tree', base, env=env)
    git(s, 'add', '-A', '--', *SHARED, 'tools', env=env)
    names = [l.split('\t') for l in git(s, 'diff', '--cached', '--name-status', '--no-renames', base, env=env).splitlines()]
    bad = [f for _, f in names if f not in (SP, SY, CF) and not re.fullmatch(r'src/game/[\w.]+\.c|include/[\w./]+\.h', f)]
    if bad:
        raise Reject('files changed that a landing may not touch: ' + ', '.join(bad))
    new = {f: git(s, 'show', ':' + f, env=env) for st, f in names if st != 'D'}
    was = {f: git(s, 'show', f'{base}:{f}') for st, f in names if st != 'A'}
    if not any(f.startswith('src/game/') for f in new):
        raise Reject('nothing under src/game/ changed')
    added = '\n'.join(l[1:] for l in git(s, 'diff', '--cached', '-M', base, '--', 'src', 'include', env=env).splitlines() if l.startswith('+') and not l.startswith('+++'))
    if gate.uses_assembly(added):
        raise Reject('the source adds assembly instructions')
    word = ENV('VJ_FORBID') and re.search(ENV('VJ_FORBID'), added, re.I)
    if word:
        raise Reject(f'the source contains "{word[0]}", which this run does not allow; remove it')
    for fn in fns:
        unit, kind = covered(s, fn)
        if not unit or kind != 'Matching':
            raise Reject(f'in your slot {fn} is not in a Matching unit (unit {unit}, {kind}); land it there first')
    return {'id': f'{time.time():.3f}-{fns[0]}', 'pid': os.getpid(), 'fns': fns, 'names': names, 'new': new, 'was': was}


def plan(q, cur):
    """(writes, deletes, adds) that import request q into the tree `cur` reads; raises Reject."""
    names, new, was = q['names'], q['new'], q['was']
    if all(covered_in(cur(SP), cur(SY), cur(CF), f)[1] == 'Matching' for f in q['fns']):
        raise Reject(f"{', '.join(q['fns'])}: already linked in main")
    writes, deletes = {}, []
    for st, f in names:
        if f in (SP, CF, SY):
            continue
        c = cur(f)
        if st == 'A':
            if c is not None:
                raise Reject(f'{f} now exists in main. Run `start` again and redo the landing on the new version.')
            writes[f] = new[f]
        elif c is None:
            raise Reject(f'{f} no longer exists in main (merged by another landing). Run `start` again.')
        elif st == 'D':
            if c != was[f]:
                raise Reject(f'{f} changed in main. Run `start` again.')
            deletes.append(f)
        else:
            writes[f] = new[f] if c == was[f] else merge3(f, c, was[f], new[f])
    # splits.txt, by unit block
    if SP in new:
        b0, b1 = blocks(was[SP])[1], blocks(new[SP])[1]
        h, c = blocks(cur(SP))
        changed = {u for u in set(b0) | set(b1) if b0.get(u) != b1.get(u)}
        for u in changed:
            if c.get(u) != b0.get(u):
                raise Reject(f'splits.txt: the {u} block changed in main. Run `start` again.')
        keep = [b for u, b in c.items() if u not in changed]
        for u in sorted((u for u in changed if u in b1), key=lambda u: rng(b1[u]) or (0, 0)):
            b = b1[u]; r = rng(b)
            if not r:
                raise Reject(f'splits.txt: {u} has no .text range')
            i = next((i for i, x in enumerate(keep) if rng(x) and rng(x)[0] > r[0]), len(keep))
            keep.insert(i, b)
        writes[SP] = h + '\n\n' + '\n\n'.join(keep) + '\n'
        secs = {}
        for u, bk in blocks(writes[SP])[1].items():
            for sec, a, e in re.findall(r'(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', bk):
                secs.setdefault(sec, []).append((int(a, 16), int(e, 16), u))
        for sec, l in secs.items():
            l.sort()
            for p, q_ in zip(l, l[1:]):
                if p[1] > q_[0]:
                    raise Reject(f'splits.txt: {sec} ranges of {p[2]} and {q_[2]} overlap in main. Run `start` again and fix the placement.')
    # configure.py, Object() lines only
    if CF in new:
        strip = lambda t: re.sub(r'(?m)^ +Object\([^"\n]*"game/[^"]+".*\n', '', t)
        if strip(was[CF]) != strip(new[CF]):
            raise Reject('configure.py: only the Object() lines of game units may change')
        o0, o1 = objs(was[CF]), objs(new[CF]); t = cur(CF); oc = objs(t); top = ''
        for u in sorted(set(o0) | set(o1)):
            if o0.get(u) == o1.get(u):
                continue
            if oc.get(u) != o0.get(u):
                raise Reject(f'configure.py: the {u} line changed in main. Run `start` again.')
            if u in o0:
                t = t.replace(o0[u] + '\n', o1[u] + '\n' if u in o1 else '', 1)
            else:
                if 'Object(Matching,' not in o1[u]:
                    raise Reject(f'configure.py: {u} is not Matching')
                top += o1[u] + '\n'
        if t.count(game.GAME_ANCHOR) != 1:
            raise Reject('configure.py: the list of game units was not found')
        writes[CF] = t.replace(game.GAME_ANCHOR, game.GAME_ANCHOR + top, 1)
    if SY in new:
        writes[SY] = merge3(SY, cur(SY), was[SY], new[SY])
    return writes, deletes


def disk(f):
    return (MAIN / f).read_text() if (MAIN / f).exists() else None


def changes():
    """Files of main that differ from its last commit, among those a landing changes"""
    return {l[3:] for l in git(MAIN, 'status', '--porcelain', '--no-renames', '-uall', '--', *SHARED).splitlines()}


def undo(files):
    """Put these files of main back to its last commit, and rebuild."""
    git(MAIN, 'reset', '-q', '--', *files, check=False)
    for f in files:
        if git(MAIN, 'ls-tree', '--name-only', 'HEAD', '--', f).strip():
            git(MAIN, 'checkout', 'HEAD', '--', f)
        else:
            (MAIN / f).unlink(missing_ok=True)
    ok, text = build(MAIN)
    return 'main restored; build ' + ('OK' if ok else 'BROKEN: ' + text[-500:])


def import_group(qs):
    """Import requests together: one build and check, one commit each. Returns {id: text} for those that landed or
    were refused. Raises Reject, with main restored, if the group as a whole does not pass."""
    result, steps, over = {}, [], {}
    cur = lambda f: over[f] if f in over else disk(f)
    subject = lambda q: f"Link {', '.join(q['fns'])} as Matching"
    for q in qs:
        try:
            w, d = plan(q, cur)
        except Reject as e:
            result[q['id']] = f'REJECTED: {e}'; continue
        over.update(w); over.update({f: None for f in d}); steps.append((q, w, d))
    if not steps:
        return result
    write(JOURNAL, json.dumps({'fns': [f for q, *_ in steps for f in q['fns']], 'head': git(MAIN, 'rev-parse', 'HEAD').strip(),
                               'subjects': [subject(q) for q, *_ in steps], 'files': sorted(over)}))
    old = {sig: signal.signal(sig, interrupted) for sig in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP)}
    put = lambda f, x: (MAIN / f).unlink(missing_ok=True) if x is None else (MAIN / f).write_text(x)
    try:
        for f, x in over.items():
            put(f, x)
        ok, checked = gate.verify(MAIN)
        if not ok:
            raise Reject('main does not pass with this change: ' + checked)
        for q, *_ in steps:
            for f in q['fns']:
                if covered(MAIN, f)[1] != 'Matching':
                    raise Reject(f'{f} is not covered by a Matching unit after the import')
        # one commit per request: the shared files go through the state each request left them in
        for sig in old:
            signal.signal(sig, signal.SIG_IGN)
        lines = []
        for q, w, d in steps:
            for f, x in w.items():
                if disk(f) != x:
                    put(f, x)
            files = [*w, *d]; git(MAIN, 'add', '-A', '--', *files)
            units = {f: covered(MAIN, f)[0] for f in q['fns']}
            u = units[q['fns'][0]]; also = f' (in {u})' if len(set(units.values())) == 1 and u != f"game/{q['fns'][0]}.c" else ''
            git(MAIN, 'commit', '-qm', subject(q) + also + TRAILER, '--', *files)
            sha = git(MAIN, 'log', '-1', '--format=%h').strip()
            for f in q['fns']:
                lines.append(json.dumps({'fn': f, 'commit': sha, 'unit': units[f], 'time': time.strftime('%F %T'), 'files': files}) + '\n')
            result[q['id']] = f"LANDED {' '.join(q['fns'])} {sha} unit {u}; {checked}" + (f' (checked together with {len(steps) - 1} other landings)' if len(steps) > 1 else '')
        if any(disk(f) != x for f, x in over.items()) or changes():
            print('WARNING: main differs from the tree that was checked; report this')
        with open(STATE / 'landed.jsonl', 'a') as f:
            f.writelines(lines)
    except BaseException:
        for sig in old:
            signal.signal(sig, signal.SIG_IGN)   # let the undo finish
        # back to the last commit (the one before the group, or the last of its commits that was made)
        print(f'({undo(over)})')
        JOURNAL.unlink(missing_ok=True)
        raise
    finally:
        for sig, h in old.items():
            signal.signal(sig, h)
    JOURNAL.unlink(missing_ok=True)
    return result


def alive(pid):
    try:
        os.kill(pid, 0); return True
    except OSError:
        return False


def finish(n, *fns):
    q = request(n, list(fns))
    (QUEUE / 'done').mkdir(parents=True, exist_ok=True)
    mine, done = QUEUE / f"{q['id']}.json", QUEUE / 'done' / q['id']
    write(mine, json.dumps(q))
    try:
        with lock(MAIN / 'build/build.lock'):
            if not done.exists():
                recover()
                if changes():
                    raise Reject('MAIN HAS UNCOMMITTED CHANGES: stop and report this, do not retry')
                group = [q]
                for f in sorted(QUEUE.glob('*.json')):
                    if f != mine and len(group) < 8:
                        o = json.loads(f.read_text())
                        if alive(o['pid']) and not (QUEUE / 'done' / o['id']).exists():
                            group.append(o)
                        elif not alive(o['pid']):
                            f.unlink(missing_ok=True)
                try:
                    res = import_group(group)
                except Reject as e:
                    if len(group) == 1 or 'interrupted by signal' in str(e):
                        raise
                    print(f'(a group of {len(group)} did not pass together; landing this one alone)')
                    res = import_group([q])   # the others try again themselves
                for i, text in res.items():
                    write(QUEUE / 'done' / i, text)
        text = done.read_text()
    finally:
        mine.unlink(missing_ok=True)
    done.unlink(missing_ok=True)
    print(text)
    if not text.startswith('LANDED'):
        sys.exit(2)
    release(n)
    task_done(n, landed=fns)


def recover():
    """Undo a landing that was killed before it could undo itself. Call with main's build.lock held. Touches only
    the files that landing had listed, and only if nothing but its own commits was made since."""
    if not JOURNAL.exists():
        return
    j = json.loads(JOURNAL.read_text())
    def building(e):
        try:
            return os.readlink(e / 'cwd') == str(MAIN) and (e / 'cmdline').read_bytes().split(b'\0')[0].endswith(b'ninja')
        except OSError:
            return False
    for _ in range(90):   # its build may still be running
        if not any(building(e) for e in Path('/proc').iterdir() if e.name.isdigit()):
            break
        time.sleep(2)
    left = changes()
    if left:
        since = git(MAIN, 'log', '--format=%s', f"{j['head']}..HEAD").splitlines()
        if left - set(j['files']) or not all(x.startswith(tuple(j['subjects'])) for x in since):
            raise Reject('MAIN HAS UNCOMMITTED CHANGES that no landing made: stop and report this, do not retry')
        print(f"(undid an interrupted landing of {', '.join(j['fns'])}: {undo(j['files'])})")
    JOURNAL.unlink()


def interrupted(sig, frame):
    raise Reject(f'interrupted by signal {sig}; main was restored. Run finish again, without a timeout')


def check(n, *files):
    s = slot(n)
    paths = [str(s / f if (s / f).exists() else Path(f).resolve()) for f in files]
    print(gate.run(python('tools/hand_check.py', *paths), s)[1].rstrip())


def asm(n, *fns):
    """Write each function's original assembly, as show_asm prints it, into the work folder."""
    s = slot(n)
    for fn in fns:
        covered(s, fn)   # the name must be known
        code, text = gate.run(python('tools/show_asm.py', fn), s)
        if code:
            raise Reject(text[-1500:])
        (s / f'build/wip/work/{fn}.asm').write_text(text)


PROBE = """
import sys, json; sys.path.insert(0, 'tools')
import strict_check; from pathlib import Path
src, fns = sys.argv[1], sys.argv[2:]
out = {'problems': [], 'placement': {}, 'align': {}}
for fn in fns:
    r = strict_check.verify_source(fn, Path(src))
    if r is None or not r.ok:
        out['problems'].append(fn + ': ' + ('; '.join(map(str, r.problems[:6])) if r else "doesn't compile"))
        continue
    for k, v in r.placement.items():
        if out['placement'].setdefault(k, list(v)) != list(v):
            out['problems'].append(f'{fn}: {k} placed at {[hex(x) for x in v]}, but {[hex(x) for x in out["placement"][k]]} for another function')
    out['align'].update(r.section_align)
print('@@' + json.dumps(out))
"""


def add(n, fn, src, *others):
    s = slot(n); src = Path(src) if Path(src).is_absolute() else s / src
    text = src.read_text()
    syms = (s / SY).read_text(); fns = [fn, *others]; at = {}
    for f in fns:
        m = re.search(rf'(?m)^{re.escape(f)} = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', syms)
        if not m:
            raise Reject(f'{f}: not a .text function in symbols.txt')
        at[f] = (int(m[1], 16), int(m[1], 16) + int(m[2], 16))
    fns.sort(key=lambda f: at[f][0])
    for a, b in zip(fns, fns[1:]):
        if at[b][0] - at[a][1] not in range(0, 16):
            raise Reject(f'{a} ends at {at[a][1]:X} but {b} starts at {at[b][0]:X}: name every function in between')
    lo, hi = at[fns[0]][0], at[fns[-1]][1]
    before = (s / SP).read_text(); h, c = blocks(before)
    gone = [u for u, b in c.items() if rng(b) and rng(b)[0] < hi and rng(b)[1] > lo]
    for u in gone:
        a, b = rng(c[u])
        if a < lo or b > hi:
            raise Reject(f'{u} covers {a:X}..{b:X}, more than the functions you named: name them all')
        del c[u]
    # the units this one replaces must not count as neighbours in the placement check
    (s / SP).write_text(h + '\n\n' + '\n\n'.join(c.values()) + '\n')
    try:
        _, out = gate.run(python('-c', PROBE, str(src), *fns), s)
    finally:
        (s / SP).write_text(before)
    if '@@' not in out:
        raise Reject('strict check did not run: ' + out[-1500:])
    res = json.loads(out.split('@@')[1].splitlines()[0])
    if res['problems']:
        raise Reject('strict check:\n  ' + '\n  '.join(res['problems']))
    unit = f'game/{fns[0]}.c'
    t = (s / CF).read_text()
    for u in gone:
        t = re.sub(rf'(?m)^ +Object\([^"\n]*"{re.escape(u)}".*\n', '', t)
        (s / 'src' / u).unlink(missing_ok=True)
    block = f'{unit}:\n\t.text       start:0x{lo:08X} end:0x{hi:08X}' + ''.join(f'\n\t{k:<11} start:0x{a:08X} end:0x{b:08X}' for k, (a, b) in sorted(res['placement'].items()))
    order = list(c.values()); i = next((i for i, x in enumerate(order) if rng(x) and rng(x)[0] > lo), len(order))
    order.insert(i, block)
    align = f', section_align={res["align"]!r}'.replace("'", '"') if res['align'] else ''
    (s / 'src' / unit).write_text(text)
    (s / SP).write_text(h + '\n\n' + '\n\n'.join(order) + '\n')
    (s / CF).write_text(t.replace(game.GAME_ANCHOR, game.GAME_ANCHOR + f'            Object(Matching, "{unit}"{align}),\n', 1))
    with build_turn():
        ok, out = build(s)
    print(block + (f'\nreplaced units: {", ".join(gone)}' if gone else ''))
    if not ok:
        raise Reject('the slot does not build to the original main.dol with this unit (it is left in place; fix and run add again):\n' + out)
    print(f'ADDED {fn} in {unit} in slot {n}; main.dol: OK. Now run finish.')


def fixes(path):
    L = json.loads(Path(path).read_text()); touched = []
    with lock(MAIN / 'build/build.lock'):
        recover()
        if changes():
            raise Reject('main has uncommitted changes')
        try:
            for x in L:
                f = MAIN / x['file']; t = f.read_text() if f.exists() else ''
                if not re.fullmatch(r'(src|include)/[\w./]+\.[ch]', x['file']):
                    print('skipped, not a C source:', x['file']); continue
                if t.count(x['old']) != 1:
                    print('skipped, text not found once:', x['file'], repr(x['old'][:70])); continue
                bare = lambda z: re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/', ' ', z, flags=re.S))
                if bare(t) != bare(t.replace(x['old'], x['new'])):
                    print('skipped, changes code:', x['file'], repr(x['old'][:70])); continue
                f.write_text(t.replace(x['old'], x['new'])); touched.append(x['file'])
            if not touched:
                print('nothing to apply'); return
            ok, text = gate.verify(MAIN)
            if not ok:
                raise Reject('main does not pass after the comment fixes: ' + text)
            fs = sorted(set(touched)); git(MAIN, 'add', '--', *fs)
            git(MAIN, 'commit', '-qm', f'Correct comments in {len(fs)} files{TRAILER}', '--', *fs)
        except BaseException:
            if touched:
                print(f'({undo(sorted(set(touched)))})')
            raise
    print(f'applied {len(touched)} of {len(L)} fixes in {len(set(touched))} files:', git(MAIN, 'log', '-1', '--format=%h').strip())


QFILE, TAKEN, STUCK = STATE / 'queue.json', STATE / 'taken.json', STATE / 'stuck.json'


@contextlib.contextmanager
def queue_file():
    """The shared task list: {fns, size, tries, note} items, largest first. Yields (queue, taken, stuck), saves them."""
    with lock(STATE / 'queue.lock'):
        load = lambda p, d: json.loads(p.read_text()) if p.exists() else d
        q, t, k = load(QFILE, []), load(TAKEN, {}), load(STUCK, [])
        yield q, t, k
        for p, x in ((QFILE, q), (TAKEN, t), (STUCK, k)):
            write(p, json.dumps(x, indent=0))


def linked(fns):
    sp, sy, cf = ((MAIN / f).read_text() for f in (SP, SY, CF))
    return [f for f in fns if covered_in(sp, sy, cf, f)[1] == 'Matching']


def next_task(n):
    """Give this slot its next task: the one it was on if that was never finished, else the largest left."""
    permit(n)
    n = str(int(n))
    empty = False
    with queue_file() as (q, taken, stuck):
        item = taken.pop(n, None); again = bool(item)
        while True:
            if item:
                done = linked(item['fns']); item['fns'] = [f for f in item['fns'] if f not in done]
                if item['fns']:
                    break
            if not q:
                empty = True; break
            item, again = q.pop(0), False
        if not empty:
            taken[n] = item
    if empty:
        release(n); print('QUEUE EMPTY'); return
    fns = item['fns']
    print(f"TASK for slot {n}: {', '.join(fns)}  (largest {item['size']} bytes; attempt {item['tries'] + 1})")
    if again:
        print('An earlier worker in this slot was cut off on this task; its files may still be in the work folder.')
    if item.get('note'):
        print('Last report on it:', item['note'][:1500])
    sys.stdout.flush()
    start(n, *fns)


def task_done(n, landed=(), failed=None, note=''):
    """Bookkeeping when functions of a slot's task landed, or one was given up for now."""
    if ENV('VJ_QUEUE') == '0':
        return
    n = str(int(n))
    with queue_file() as (q, taken, stuck):
        item = taken.get(n)
        if item:
            if failed and failed in item['fns']:
                back = {'fns': [failed], 'size': item['size'], 'tries': item['tries'] + 1, 'note': note}
                if back['tries'] >= 4:
                    stuck.append(back)
                else:
                    i = next((i for i, x in enumerate(q) if x['size'] < back['size']), len(q)); q.insert(i, back)
            item['fns'] = [f for f in item['fns'] if f not in landed and f != failed]
            if not item['fns']:
                del taken[n]


def park(n, fn, *note):
    s = slot(n); d = STATE / 'drafts' / fn
    covered(s, fn)
    keep = [p for p in (s / 'build/wip/work').iterdir() if p.suffix in ('.c', '.md', '.h') and p.stat().st_size < 400_000]
    if keep:
        shutil.rmtree(d, ignore_errors=True); d.mkdir(parents=True)
    for p in keep:
        shutil.copy2(p, d)
    release(n)
    task_done(n, failed=fn, note=' '.join(note))
    print(f'saved {len(keep)} files to {d}')


def main():
    slot_commands = {'next': (next_task, 0), 'start': (start, 1), 'check': (check, 1), 'asm': (asm, 1), 'add': (add, 2),
                     'build': (None, 0), 'finish': (finish, 1), 'park': (park, 1)}
    cmd, *args = sys.argv[1:] or ['']
    if cmd in slot_commands:
        if len(args) < 1 + slot_commands[cmd][1] or not args[0].isdigit():
            sys.exit(__doc__)
    elif (cmd, len(args)) not in (('fixes', 1), ('recover', 0)):
        sys.exit(__doc__)
    if RUN.exists():   # a slot's own copy of this tool: use the one the slot was made with, so that the gate is main's
        tool = json.loads(RUN.read_text())['tool']
        if tool != str(HERE):
            os.execv(sys.executable, [sys.executable, tool + '/vj.py', *sys.argv[1:]])
    if MAIN in SLOTS.parents:
        sys.exit('the slots folder must be outside the main checkout')
    # stay out of the way of everything else on this computer. finish goes ahead of the rest of the run, because others
    # wait for the lock it holds
    if ENV('VJ_CORES'):
        os.sched_setaffinity(0, {int(x) for x in ENV('VJ_CORES').split(',')})
    os.sched_setscheduler(0, os.SCHED_BATCH if cmd in ('finish', 'fixes', 'recover') else os.SCHED_IDLE, os.sched_param(0))
    os.nice(12)
    STATE.mkdir(parents=True, exist_ok=True); SLOTS.mkdir(parents=True, exist_ok=True)
    try:
        if cmd == 'fixes':
            fixes(args[0])
        elif cmd == 'recover':
            with lock(MAIN / 'build/build.lock'):
                recover()
            print('main has uncommitted changes' if changes() else 'main is clean')
        else:
            n = args[0]; active = SLOTS / 'active' / str(int(n))
            if active.exists():
                active.touch()
            if cmd not in ('next', 'start') and not slot(n).exists():
                raise Reject(f'there is no slot {n} in {SLOTS}; `start` makes it')
            if cmd == 'build':
                with build_turn():
                    ok, text = build(slot(n))
                print(text); sys.exit(0 if ok else 1)
            slot_commands[cmd][0](*args)
            if cmd == 'asm':
                print('written to', slot(n) / 'build/wip/work')
    except Reject as e:
        print('REJECTED:', e); sys.exit(2)


if __name__ == '__main__':
    main()
