#!/usr/bin/env python3
"""Prove the project is in a good state and update the progress tables.

  python3 tools/checkpoint.py [--commit]

--commit also commits the tables to git. Runs every check in order and stops at the first failure:
  1. with --commit, no uncommitted splits.txt, configure.py, src/ or include/; without it that's only a note
  2. configure and a full build, with the build's own exit status
  3. main.dol's hash against config/GVJE08/build.sha1, because a failed configure leaves an old
     main.dol on disk that still hashes correctly
  4. tools/audit_units.py: every source is configured, and every configured unit has a source
  5. tools/strict_check.py --linked: every linked function matches its original bytes
  6. tools/test_strict_check_absolute.py: the strict check's hardware-address table hides no mistake
  7. tools/test_strict_check_data_addresses.py: the strict check compares addresses kept in data
  8. tools/test_strict_check_overlap.py: it reports data that overlaps another unit, and only that
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import game
import update_status


def run(*command, shell=False):
    return subprocess.run(command[0] if shell else command, cwd=ROOT, capture_output=True, text=True, shell=shell)


def require(ok, label, detail=""):
    print(f"{'ok  ' if ok else 'FAIL'} {label}")
    if not ok:
        sys.exit(detail[-2000:] if detail else 1)


def main():
    if set(sys.argv[1:]) - {"--commit"}:
        sys.exit(__doc__)
    with decomp.build_lock():
        checkpoint()


def checkpoint():
    commit = "--commit" in sys.argv
    dirty = run("git", "status", "--porcelain", "config", "configure.py", "src", "include").stdout
    if commit or not dirty.strip():
        require(not dirty.strip(), "no uncommitted config or sources", dirty)
    else:
        print(f"note uncommitted config or sources: {len(dirty.splitlines())} files")
    configure = run(sys.executable, "configure.py")
    require(configure.returncode == 0, "configure", configure.stdout + configure.stderr)
    build = run("ulimit -v 6000000; ninja -j4 2>&1", shell=True)
    require(build.returncode == 0, "build", build.stdout)
    # FORCE_COLOR or CLICOLOR_FORCE in the environment would put colour codes inside the text checked below.
    digest = run("ulimit -v 6000000; NO_COLOR=1 build/tools/dtk shasum -c "
                 f"config/{game.VERSION}/build.sha1 2>&1", shell=True)
    require(digest.returncode == 0 and "main.dol: OK" in digest.stdout, "main.dol hash", digest.stdout)
    audit = run(sys.executable, "tools/audit_units.py")
    require(audit.returncode == 0 and "no problems" in audit.stdout, "unit audit", audit.stdout)
    strict = run(sys.executable, "tools/strict_check.py", "--linked")
    require(strict.returncode == 0, f"strict check: {strict.stdout.strip().splitlines()[-1]}", strict.stdout)
    absolute = run(sys.executable, "tools/test_strict_check_absolute.py")
    last = (absolute.stdout.strip().splitlines() or ["no output"])[-1]
    require(absolute.returncode == 0, f"hardware-address tests: {last}", absolute.stdout + absolute.stderr)
    stored = run(sys.executable, "tools/test_strict_check_data_addresses.py")
    last = (stored.stdout.strip().splitlines() or ["no output"])[-1]
    require(stored.returncode == 0, f"data-address tests: {last}", stored.stdout + stored.stderr)
    overlap = run(sys.executable, "tools/test_strict_check_overlap.py")
    last = (overlap.stdout.strip().splitlines() or ["no output"])[-1]
    require(overlap.returncode == 0, f"overlap tests: {last}", overlap.stdout + overlap.stderr)
    update_status.main()
    changed = run("git", "status", "--porcelain", *update_status.FILES).stdout
    if commit and changed.strip():
        n = update_status.numbers()
        message = f"Checkpoint: {n['functions']:,} functions, {update_status.percent(n['code'], n['code_total'])} of code"
        made = run("git", "commit", "-qm", message, "--", *update_status.FILES)
        require(made.returncode == 0, "commit", made.stderr)
        print(run("git", "log", "--oneline", "-1").stdout.strip())


if __name__ == "__main__":
    main()
