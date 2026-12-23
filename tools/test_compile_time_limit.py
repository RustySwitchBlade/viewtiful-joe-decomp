#!/usr/bin/env python3
"""Checks the time limits on the compiles in tools/test_strict_check.py, tools/decomp.py and the tools that use it.

  python3 tools/test_compile_time_limit.py

A compiler under wibo can go to sleep for good; without a limit one such compile froze the
mutation suite. A real hang can't be produced on demand, so the limit is set far below what any
compile takes: the compile is then cut off the way a hung one would be. The cases show that this
ends the run with an error instead of a skipped case, and that with the normal limit a real
compile gives the same object as before.
"""
import os
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import cw_check
import cw_search
import decomp
import match_search
import strict_check
import test_strict_check as suite

UNIT = "game/fn_801A4B78.c"
FUNCTION = "fn_801A4B78"
failures = []


def case(name, ok, detail=""):
    print(("ok   " if ok else "FAIL ") + name + (f": {detail}" if detail and not ok else ""))
    if not ok:
        failures.append(name)


def alive(pid):
    try:
        os.kill(pid, 0)
        return True
    except ProcessLookupError:
        return False


def cut_off_in_worker(source):
    suite.COMPILE_TIMEOUT = 0.001
    suite.compile_object(source)


def decomp_cut_off_in_worker(source):
    decomp.COMPILE_TIMEOUT = 0.001
    decomp.compiled(FUNCTION, source)


def main():
    source = ROOT / "src" / UNIT
    normal = suite.COMPILE_TIMEOUT
    case("the limit is far above a normal compile (under 2 s) and finite", 60 <= normal <= 600, str(normal))

    start = time.time()
    elf = suite.compile_object(source)
    took = time.time() - start
    case("with the normal limit a real compile gives an object", any(suite.contents(elf)[0]))
    case("... which the strict check accepts as the original", strict_check.check_function(elf, FUNCTION, unit=UNIT).ok)
    case("... in far less time than the limit", took < normal / 10, f"{took:.1f} s")

    suite.COMPILE_TIMEOUT = 0.001
    raised = None
    try:
        suite.compile_object(source)
    except suite.CompilerHung as error:
        raised = error
    case("a compile cut off by the limit raises CompilerHung", raised is not None)
    case("... and the error names the source", raised is not None and UNIT.split("/")[1] in str(raised), str(raised))
    case("CompilerHung is not an Exception", not issubclass(suite.CompilerHung, Exception))

    # test_unit skips a mutation whose compile raises Exception or SystemExit. A hang must not go that way.
    swallowed = False
    try:
        try:
            suite.compile_object(source)
        except (SystemExit, Exception):
            swallowed = True
    except suite.CompilerHung:
        pass
    case("the suite's 'skip this mutation' handler does not swallow it", not swallowed)

    suite.COMPILE_TIMEOUT = normal
    surfaced = False
    try:
        with ProcessPoolExecutor(max_workers=1) as pool:
            list(pool.map(cut_off_in_worker, [source]))
    except BaseException:  # which error the parent gets depends on the pool; it must not be silence
        surfaced = True
    case("cut off inside a pool worker, the parent gets an error, not a result", surfaced)

    # The same for decomp.compiled, which the suite, the single-function check and the landing
    # helpers all compile through.
    normal = decomp.COMPILE_TIMEOUT
    case("decomp: the limit is far above a normal compile and finite", 60 <= normal <= 600, str(normal))
    start = time.time()
    got = decomp.compiled(FUNCTION, source)
    took = time.time() - start
    case("decomp: with the normal limit a real compile matches the original",
         [x[0] for x in got] == [x[0] for x in decomp.original(FUNCTION)])
    case("decomp: ... in far less time than the limit", took < normal / 10, f"{took:.1f} s")

    decomp.COMPILE_TIMEOUT = 0.001
    raised = None
    try:
        decomp.compiled(FUNCTION, source)
    except decomp.CompilerHung as error:
        raised = error
    case("decomp: a compile cut off by the limit raises CompilerHung", raised is not None)
    case("decomp: ... and the error names the source", raised is not None and UNIT.split("/")[1] in str(raised), str(raised))
    case("decomp: CompilerHung is not an Exception or a SystemExit",
         not issubclass(decomp.CompilerHung, (Exception, SystemExit)))
    swallowed = False
    try:
        try:
            decomp.compiled(FUNCTION, source)
        except (SystemExit, Exception):
            swallowed = True
    except decomp.CompilerHung:
        pass
    case("decomp: the suite's 'skip this mutation' handler does not swallow it", not swallowed)

    # A source that does not compile is still the ordinary outcome it was: SystemExit, not a hang.
    decomp.COMPILE_TIMEOUT = normal
    with tempfile.TemporaryDirectory() as td:
        broken = Path(td) / "broken.c"
        broken.write_text("this is not C\n")
        outcome = None
        try:
            decomp.compiled(FUNCTION, broken)
        except SystemExit as error:
            outcome = "SystemExit"
        except BaseException as error:
            outcome = type(error).__name__
        case("decomp: a source that does not compile still ends in SystemExit", outcome == "SystemExit", str(outcome))

    surfaced = False
    try:
        with ProcessPoolExecutor(max_workers=1) as pool:
            list(pool.map(decomp_cut_off_in_worker, [source]))
    except BaseException:
        surfaced = True
    case("decomp: cut off inside a pool worker, the parent gets an error, not a result", surfaced)

    # Every other compile goes through decomp.run_compiler, which has the same limit.
    codec = "int fn_801F40D8(void) {\n    return 0;\n}\n"
    with tempfile.TemporaryDirectory() as td:
        path = Path(td) / "codec.c"
        path.write_text(codec)
        match_search.SCRATCH = td
        compiles = {
            "strict_check.verify_source": lambda: strict_check.verify_source(FUNCTION, source),
            "match_search.compile_fast": lambda: match_search.compile_fast(FUNCTION, source.read_text()),
            "cw_check.disassemble": lambda: cw_check.disassemble(path)[0],
            "cw_search.compile_cw": lambda: cw_search.compile_cw("fn_801F40D8", codec, td),
        }
        for name, compile_it in compiles.items():
            decomp.COMPILE_TIMEOUT = normal
            case(f"{name}: with the normal limit it compiles", bool(compile_it()))
            decomp.COMPILE_TIMEOUT = 0.001
            raised = False
            try:
                compile_it()
            except decomp.CompilerHung:
                raised = True
            case(f"{name}: cut off by the limit it raises CompilerHung", raised)

        # A driver that hangs in cc1 has to take cc1 with it.
        decomp.COMPILE_TIMEOUT = 0.5
        pids = Path(td) / "pids"
        try:
            decomp.run_compiler(["sh", "-c", f"sleep 60 & echo $! >> {pids}; wait"])
        except decomp.CompilerHung:
            pass
        time.sleep(0.5)
        started = [int(pid) for pid in pids.read_text().split()]
        case("a compile that hangs is started twice", len(started) == 2, str(started))
        case("... and what it started itself is ended too", not any(alive(pid) for pid in started))
        decomp.COMPILE_TIMEOUT = normal

    print("time limit: " + ("all cases pass" if not failures else f"{len(failures)} FAILED"))
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
