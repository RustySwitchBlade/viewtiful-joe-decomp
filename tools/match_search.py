#!/usr/bin/env python3
"""Search source variants for game functions, scoring each against the original instructions.

  python3 tools/match_search.py MAXBYTES [LO HI] [--min BYTES] [--budget N] [--workers N]
                                [--only FN,FN] [--seconds N]

It searches the functions of MAXBYTES or less that aren't linked yet, between LO and HI. --only names functions
instead, linked or not.

Starts from autogen_game.py's m2c variants, any hand draft in parked/, and the best attempt
saved by an earlier run, then runs a best-first search over small source edits: local and
field types, casts, statement and declaration order, branch shape, loop form, call prototypes,
temporaries and register bindings. It talks to cc1 and as directly (about 10 ms a try).

A candidate only counts once the real compiler driver and tools/strict_check.py agree, and
`autogen_game.py land` then proves it against main.dol's hash. Matches go to build/wip/auto/. The best attempt for every
function goes to build/wip/search/, with scores in build/wip/search/scores.tsv, which makes a
good list of what to finish by hand.
"""
import argparse
import difflib
import heapq
import os
import random
import re
import resource
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import autogen_game as auto
import decomp
import game
import strict_check

SEARCH = ROOT / "build/wip/search"
WIBO = str(decomp.BUILD / "tools/wibo")
CC1 = str(decomp.PRODG / "cc1.exe")  # for functions with the usual flags; see decomp.toolchain
AS = str(decomp.BUILD / "binutils/powerpc-eabi-as")
OBJDUMP = str(decomp.OBJDUMP)
ENV = {**os.environ, "SN_NGC_PATH": str(decomp.PRODG)}
INT_TYPES = ["s32", "u32", "s16", "u16", "s8", "u8"]
WORKER_MEMORY_LIMIT = 2 * 1024 ** 3
REG = re.compile(r"\b[rf]\d+\b")
COMMENT = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.)*'""", re.S)  # or a literal that may contain one
HEADERS = {}
SCRATCH = None
WORKDIR = None


def workdir():
    global WORKDIR
    if WORKDIR is None:
        WORKDIR = os.path.join(SCRATCH, str(os.getpid()))
        os.makedirs(WORKDIR, exist_ok=True)
    return WORKDIR


def preprocess(source, *flags):
    return subprocess.run(["cpp", "-P", "-I", str(ROOT / "include"), "-I", str(game.BUILT / "include"), *flags, "-"],
                          input=source, capture_output=True, text=True).stdout


def flatten(text):
    """The source with its #include lines expanded, cached because every candidate shares them.
    cc1 doesn't preprocess, so macros the headers define (NULL) have to be expanded here too, and
    comments removed."""
    lines = COMMENT.sub(lambda m: " " if m.group(0)[0] == "/" else m.group(0), text).split("\n")
    includes = tuple(l for l in lines if l.startswith("#include"))
    rest = [l for l in lines if not l.startswith("#include")]
    if any(l.startswith("#") for l in rest):
        includes, rest = (tuple(lines), [])
    if includes not in HEADERS:
        source = "\n".join(includes) + "\n"
        builtin = set(preprocess("", "-dM").splitlines())
        macros = {}
        for line in preprocess(source, "-dM").splitlines():
            m = re.match(r"#define (\w+)(\(?)\s*(.*)$", line)
            if line not in builtin and m:
                macros[m.group(1)] = None if m.group(2) else m.group(3)
        HEADERS[includes] = (preprocess(source), macros)
    header, macros = HEADERS[includes]
    body = "\n".join(rest)
    names = set(re.findall(r"\b[A-Za-z_]\w*\b", body)) & set(macros)
    if any(macros[name] is None for name in names):
        return preprocess(source_for(includes, body))
    for name in names:
        body = re.sub(rf"\b{name}\b", macros[name], body)
    return header + "\n" + body + "\n"


def source_for(includes, body):
    return "\n".join(includes) + "\n" + body + "\n"


def without_known_prototypes(text):
    """m2c guesses prototypes for functions the headers already declare, which then conflict."""
    lines = text.split("\n")
    includes = tuple(l for l in lines if l.startswith("#include"))
    header = flatten("\n".join(includes))
    kept = []
    for line in lines:
        m = re.match(r"^\S.*?\b(\w+)\(.*\);$", line)
        if m and re.search(rf"\b{m.group(1)}\(", header):
            continue
        kept.append(line)
    return "\n".join(kept)


VECTORS = r"transform\.position|transform\.rotation|position184|vector19C|target7B8|target820|vectorAA0|offset268|position"


def vector_arguments(text):
    """A vector field of a global passed to a call is really its address."""
    return re.sub(rf"(?<![&\w.])(lbl_[0-9A-F]+\.(?:{VECTORS}))(?=\s*[,)])", r"&\1", text)


def compile_fast(fn, text):
    """Normalized instructions of fn, or None if the source doesn't compile."""
    d = workdir()
    src, out, obj = f"{d}/x.i", f"{d}/x.s", f"{d}/x.o"
    with open(src, "w") as f:
        f.write(flatten(text))
    if os.path.exists(out):
        os.remove(out)
    prodg, extra = decomp.toolchain(fn)
    r = decomp.run_compiler([WIBO, prodg / "cc1.exe", "-O2", *extra, "-quiet", src, "-o", out], env=ENV, cwd=d)
    if r.returncode or not os.path.exists(out):
        return None
    r = subprocess.run([AS, "-mgekko", out, "-o", obj], capture_output=True)
    if r.returncode:
        return None
    dump = subprocess.run([OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout
    found, current = [], False
    for line in dump.splitlines():
        m = re.match(r"^[0-9a-f]+ <(\S+)>:", line)
        if m:
            current = m.group(1) == fn
            start = int(line.split()[0], 16)
            continue
        if not current:
            continue
        m = re.match(r"^\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)
        if m:
            found.append([m.group(2).split("#")[0].split("<")[0].strip(), False, int(m.group(1), 16), None])
            local = re.search(r"<\S+?\+0x([0-9a-f]+)>", m.group(2))
            if local:
                found[-1][3] = start + int(local.group(1), 16)
        elif "R_PPC" in line and found:
            found[-1][1] = True
            # A call to another function is relocated too: only a .text target is a local branch.
            local = re.search(r"R_PPC_REL\w+\s+\.text\+0x([0-9a-f]+)", line)
            found[-1][3] = int(local.group(1), 16) if local else None
    return [with_distance(decomp.norm(i, r), None if t is None else t - at) for i, r, at, t in found]


def with_distance(ins, distance):
    """Include how far a local branch goes, so wrong block structure scores as a difference."""
    return ins if distance is None else f"{ins} ~{distance}"


def wanted(asm, fn, address):
    """The original's normalized instructions, with local branch distances."""
    result = []
    at = address
    for norm, ins in decomp.original(fn, asm):
        label = re.search(r"\.L_([0-9A-F]{8})", ins)
        result.append(with_distance(norm, int(label.group(1), 16) - at if label else None))
        at += 4
    return result


def strip(ins):
    return REG.sub("R", ins.split(" ~")[0])


class Scorer:
    """Closeness to the original: alignment-based, so an extra instruction doesn't ruin the rest."""

    def __init__(self, want):
        self.want = want
        self.exact = difflib.SequenceMatcher(None, autojunk=False)
        self.exact.set_seq2(want)
        self.loose = difflib.SequenceMatcher(None, autojunk=False)
        self.loose.set_seq2([strip(x) for x in want])

    def __call__(self, got):
        if got is None:
            return -1.0
        if got == self.want:
            return 2.0
        self.exact.set_seq1(got)
        self.loose.set_seq1([strip(x) for x in got])
        return 0.7 * self.exact.ratio() + 0.3 * self.loose.ratio()


def indent(line):
    return len(line) - len(line.lstrip())


def function_span(lines, fn):
    """(index of the signature line, index of the closing brace) of fn."""
    for i, line in enumerate(lines):
        if re.search(rf"\b{fn}\(", line) and not line.rstrip().endswith(";") and not line.startswith(" "):
            for j in range(i + 1, len(lines)):
                if lines[j] == "}":
                    return i, j
    return None


DECL = re.compile(r"^\s+(?!return\b|goto\b|break\b|continue\b)(?:register\s+)?(?:const\s+)?[A-Za-z_]\w*(?:\s+\*+\s*|\s*\*+\s*|\s+)\w+"
                  r"(?:\[\w*\])?(?:\s+asm\(\"\w+\"\))?;$")


def is_statement(line):
    s = line.strip()
    if not s or s.startswith(("}", "case ", "default:", "return", "goto", "break", "continue", "{")) or s.endswith(":"):
        return False
    return not DECL.match(line) and (s.endswith(";") or s.endswith("{"))


def statement_end(lines, i, limit):
    """Last line of the statement starting at line i, or None."""
    if lines[i].rstrip().endswith(";"):
        return i
    if not lines[i].rstrip().endswith("{"):
        return None
    d = indent(lines[i])
    for j in range(i + 1, limit):
        if indent(lines[j]) == d and lines[j].strip().startswith("}"):
            if lines[j].rstrip().endswith("{"):
                continue
            return j
    return None


def order_moves(text, fn):
    """Swap or move nearby statements, and swap local declarations (they set pseudo numbering)."""
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return
    start, end = span
    decls = [i for i in range(start + 1, end) if DECL.match(lines[i])]
    for x, a in enumerate(decls):
        for b in decls[x + 1:x + 4]:
            new = list(lines)
            new[a], new[b] = new[b], new[a]
            yield "\n".join(new)
    for i in range(start + 1, end):
        if not is_statement(lines[i]):
            continue
        j = statement_end(lines, i, end)
        if j is None:
            continue
        k, steps = j + 1, 0
        while k < end and steps < 5:
            while k < end and not lines[k].strip():
                k += 1
            if k >= end or indent(lines[k]) != indent(lines[i]) or not is_statement(lines[k]):
                break
            m = statement_end(lines, k, end)
            if m is None:
                break
            yield "\n".join(lines[:i] + lines[k:m + 1] + lines[j + 1:k] + lines[i:j + 1] + lines[m + 1:])
            if k > j + 1:
                yield "\n".join(lines[:i] + lines[k:m + 1] + lines[i:k] + lines[m + 1:])
                yield "\n".join(lines[:i] + lines[j + 1:m + 1] + lines[i:j + 1] + lines[m + 1:])
            k, steps = m + 1, steps + 1


def type_moves(text, fn):
    for m in re.finditer(r"^(\s+(?:register )?)(s32|u32|s16|u16|s8|u8)( \w+(?: asm\(\"\w+\"\))?;)$", text, re.M):
        for t in INT_TYPES:
            if t != m.group(2):
                yield text[:m.start(2)] + t + text[m.end(2):]
    sig = re.search(rf"\b{fn}\(([^)]*)\)", text)
    if sig:
        for m in re.finditer(r"\b(s32|u32|s16|u16|s8|u8) (\w+)", sig.group(1)):
            for t in INT_TYPES:
                if t != m.group(1):
                    at = sig.start(1) + m.start(1)
                    yield text[:at] + t + text[at + len(m.group(1)):]
    head = re.search(rf"^(s32|u32|s16|u16|s8|u8|void) (\*?){fn}\(", text, re.M)
    if head and not head.group(2):
        for t in INT_TYPES + ["void"]:
            if t != head.group(1):
                yield text[:head.start(1)] + t + text[head.end(1):]


def cast_moves(text, fn):
    start = text.find(f"{fn}(")
    for m in re.finditer(r"\((?:s8|u8|s16|u16|s32|u32|f32|f64|void \*)\) ", text[start:]):
        yield text[:start + m.start()] + text[start + m.end():]
    body = text[start:]
    for kind in ("s32", "f32", "u8", "u16", "s16", "s8", "void \\*"):
        stripped = re.sub(rf"\({kind}\) ", "", body)
        if stripped != body:
            yield text[:start] + stripped
    for m in re.finditer(r"\b(0x[0-9A-F]+|\d+)U\b", body):
        yield text[:start + m.end() - 1] + text[start + m.end():]


FIELD = re.compile(r"\(\*\((u8|s8|u16|s16|s32|u32|f32) \*\)\(\(u8 \*\)(\w+) \+ (0x[0-9A-F]+)\)\)")
SIGNS = {"u8": "s8", "s8": "u8", "u16": "s16", "s16": "u16", "s32": "u32", "u32": "s32"}
OPS = {"lbz": "u8", "stb": "u8", "lhz": "u16", "lha": "s16", "sth": "u16", "lwz": "s32", "stw": "s32", "lfs": "f32", "stfs": "f32"}


def field_moves(text, want):
    """Flip a field's signedness, everywhere or at one use, or use another width the original has."""
    groups = {}
    for m in FIELD.finditer(text):
        groups.setdefault((m.group(2), m.group(3)), []).append(m)
    widths = {}
    for ins in want:
        m = re.match(r"(\w+) [rf]\d+,(-?\d+)\(", ins)
        if m and m.group(1) in OPS:
            widths.setdefault(int(m.group(2)), set()).add(OPS[m.group(1)])
    for (base, offset), uses in groups.items():
        kinds = set(widths.get(int(offset, 16), ()))
        kinds |= {SIGNS[k] for k in kinds if k in SIGNS}
        for kind in kinds:
            new = text
            for use in reversed(uses):
                new = new[:use.start(1)] + kind + new[use.end(1):]
            if new != text:
                yield new
        if len(uses) > 1:
            for use in uses:
                for kind in kinds - {use.group(1)}:
                    yield text[:use.start(1)] + kind + text[use.end(1):]


def temp_moves(text, fn):
    """Inline a temporary into its uses, or keep a repeated field read in a new local."""
    start = text.find(f"{fn}(")
    for m in re.finditer(r"^(\s+)((?:var|temp)_\w+) = ([^;\n]+);\n", text[start:], re.M):
        name, value = m.group(2), m.group(3)
        at, after = start + m.start(), start + m.end()
        if re.search(rf"\b{name}\b", value):
            continue
        if len(re.findall(rf"^\s+{name} (?:[-+|&^]?=) ", text[start:], re.M)) != 1:
            continue
        rest = re.sub(rf"\b{name}\b", lambda _: f"({value})" if " " in value and not value.startswith("(*(") else value, text[after:])
        new = text[:at] + rest
        yield re.sub(rf"^\s+[\w ]+\*?{name}(?: asm\(\"\w+\"\))?;\n", "", new, count=1, flags=re.M)
    groups = {}
    for m in FIELD.finditer(text, start):
        groups.setdefault(m.group(0), []).append(m)
    for number, (field, uses) in enumerate(groups.items()):
        if len(uses) < 2:
            continue
        kind = uses[0].group(1)
        name = f"read_{number}"
        first_line = text.rfind("\n", 0, uses[0].start()) + 1
        line_indent = re.match(r"\s*", text[first_line:]).group(0)
        tail = re.sub(re.escape(field) + r"(?! =[^=])", name, text[first_line:])
        new = text[:first_line] + f"{line_indent}{name} = {field};\n" + tail
        open_brace = new.index("{\n", start) + 2
        yield new[:open_brace] + f"    {kind} {name};\n" + new[open_brace:]


def update_moves(text, fn):
    """`x = (T) (x + y)` as `x += y`, which can change how much is reloaded."""
    pattern = re.compile(r"^(\s+)(\(\*\(.*?\)\)|\w+) = (?:\(\w+\) )?\(+\2 ([-+|&^]) (.+?)\)+;$", re.M)
    for m in pattern.finditer(text):
        yield text[:m.start()] + f"{m.group(1)}{m.group(2)} {m.group(3)}= {m.group(4)};" + text[m.end():]
    for m in re.finditer(r"^(\s+)(\(\*\(.*?\)\)|\w+) = \(\w+\) \((\w+) ([-+|&^]) (.+?)\);$", text, re.M):
        yield text[:m.start()] + f"{m.group(1)}{m.group(2)} = {m.group(3)} {m.group(4)} {m.group(5)};" + text[m.end():]


def negate(cond):
    m = re.fullmatch(r"!\((.*)\)", cond)
    if m and balanced(m.group(1)):
        return m.group(1)
    return f"!({cond})"


def balanced(text):
    depth = 0
    for ch in text:
        depth += (ch == "(") - (ch == ")")
        if depth < 0:
            return False
    return depth == 0


def branch_moves(text, fn):
    """Swap if/else arms, and turn early returns into else arms and back: this sets block layout."""
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return
    start, end = span
    for i in range(start + 1, end):
        m = re.match(r"^(\s+)if \((.*)\) \{$", lines[i])
        if not m:
            continue
        pad, cond = m.group(1), m.group(2)
        d = len(pad)
        split, close = None, None
        for j in range(i + 1, end):
            if indent(lines[j]) == d and lines[j].strip().startswith("}"):
                if lines[j].strip() == "} else {":
                    split = j
                    continue
                if lines[j].strip() == "}":
                    close = j
                break
        if close is None:
            continue
        if split is not None:
            a, b = lines[i + 1:split], lines[split + 1:close]
            yield "\n".join(lines[:i] + [f"{pad}if ({negate(cond)}) {{"] + b + [f"{pad}}} else {{"] + a + [f"{pad}}}"] + lines[close + 1:])
            if not a or not b:
                continue
            if b[-1].strip().startswith("return") or a[-1].strip().startswith("return"):
                yield "\n".join(lines[:i + 1] + a + [f"{pad}}}"] + b + lines[close + 1:])
            continue
        # No else arm: the rest of the enclosing block can become one.
        arm = lines[i + 1:close]
        if not arm or not arm[-1].strip().startswith("return"):
            continue
        k = close + 1
        while k < end and (not lines[k].strip() or indent(lines[k]) >= d):
            k += 1
        rest = lines[close + 1:k]
        if not rest:
            continue
        yield "\n".join(lines[:i + 1] + arm + [f"{pad}}} else {{"] + rest + [f"{pad}}}"] + lines[k:])
        kept = arm[:-1] if arm[-1].strip() == "return;" else arm
        yield "\n".join(lines[:i] + [f"{pad}if ({negate(cond)}) {{"] + rest + [f"{pad}}} else {{"] + kept + [f"{pad}}}"] + lines[k:])


def terms(cond):
    """Spans of the top-level && and || terms of a condition."""
    spans, depth, begin, i = [], 0, 0, 0
    while i < len(cond):
        ch = cond[i]
        depth += (ch == "(") - (ch == ")")
        if depth == 0 and cond[i:i + 2] in ("&&", "||"):
            spans.append((begin, i))
            i += 2
            begin = i
            continue
        i += 1
    spans.append((begin, len(cond)))
    return spans


INVERSE = {"<": ">=", ">": "<=", "<=": ">", ">=": "<"}


def top_compare(term):
    depth, i = 0, 0
    while i < len(term):
        ch = term[i]
        depth += (ch == "(") - (ch == ")")
        if depth == 0:
            for op in ("<=", ">=", " < ", " > "):
                if term.startswith(op, i):
                    return i, op.strip(), len(op)
        i += 1
    return None


def compare_moves(text):
    """`a > b` against `!(a <= b)`: for floats these lower to different branches."""
    for m in re.finditer(r"^(\s+)(if|while) \((.*)\) \{$", text, re.M):
        cond = m.group(3)
        for begin, stop in terms(cond):
            raw = cond[begin:stop]
            term = raw.strip()
            lead = raw[:len(raw) - len(raw.lstrip())]
            trail = raw[len(raw.rstrip()):]
            core = term
            while core.startswith("(") and core.endswith(")") and balanced(core[1:-1]):
                core = core[1:-1]
            neg = re.fullmatch(r"!\((.*)\)", core)
            if neg and balanced(neg.group(1)):
                found = top_compare(neg.group(1))
                if found:
                    at, op, size = found
                    inner = neg.group(1)
                    new = f"({inner[:at].strip()} {INVERSE[op]} {inner[at + size:].strip()})"
                else:
                    continue
            else:
                found = top_compare(core)
                if not found:
                    continue
                at, op, size = found
                new = f"!({core[:at].strip()} {INVERSE[op]} {core[at + size:].strip()})"
            changed = cond[:begin] + lead + new + trail + cond[stop:]
            yield text[:m.start(3)] + changed + text[m.end(3):]


def loop_moves(text):
    """Counted loops as `for`: m2c writes the do-while the compiler produced, not the source form."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        if line.strip() != "do {":
            continue
        d = indent(line)
        close = next((j for j in range(i + 1, len(lines)) if indent(lines[j]) == d and lines[j].strip().startswith("} while (")), None)
        if close is None:
            continue
        pad = " " * d
        cond = lines[close].strip()[len("} while ("):-2]
        body = lines[i + 1:close]
        if cond == "var_ctr != 0":
            at = next((k for k in range(i - 1, max(i - 6, -1), -1) if re.match(r"\s+var_ctr = \S+;$", lines[k])), None)
            if at is None:
                continue
            count = lines[at].strip()[len("var_ctr = "):-1]
            kept = [b for b in body if b.strip() != "var_ctr -= 1;"]
            new = lines[:at] + lines[at + 1:i] + [f"{pad}for (var_ctr = 0; var_ctr < {count}; var_ctr++) {{"] + kept + [f"{pad}}}"] + lines[close + 1:]
            yield "\n".join(new)
            continue
        guard = re.match(r"^(\s+)if \((.*)\) \{$", lines[i - 1]) if i else None
        if guard and guard.group(2) == cond and close + 1 < len(lines) and lines[close + 1].strip() == "}":
            yield "\n".join(lines[:i - 1] + [f"{guard.group(1)}while ({cond}) {{"] + body + [f"{guard.group(1)}}}"] + lines[close + 2:])
            step = next((b for b in reversed(body) if re.match(r"\s+\w+ \+= \S+;$", b)), None)
            setup = next((k for k in range(i - 2, max(i - 6, -1), -1) if step and re.match(rf"\s+{step.split()[0]} = \S+;$", lines[k])), None)
            if step and setup is not None:
                kept = list(body)
                kept.remove(step)
                head = f"{guard.group(1)}for ({lines[setup].strip()[:-1]}; {cond}; {step.strip()[:-1]}) {{"
                yield "\n".join(lines[:setup] + lines[setup + 1:i - 1] + [head] + kept + [f"{guard.group(1)}}}"] + lines[close + 2:])
        step = next((b for b in reversed(body) if re.match(r"\s+\w+ \+= \S+;$", b)), None)
        setup = next((k for k in range(i - 1, max(i - 5, -1), -1) if step and re.match(rf"\s+{step.split()[0]} = \S+;$", lines[k])), None)
        if step and setup is not None:
            kept = list(body)
            kept.remove(step)
            head = f"{pad}for ({lines[setup].strip()[:-1]}; {cond}; {step.strip()[:-1]}) {{"
            yield "\n".join(lines[:setup] + lines[setup + 1:i] + [head] + kept + [f"{pad}}}"] + lines[close + 1:])


def binding_moves(text, fn):
    """Bind or unbind one local. m2c names locals after the register the original keeps them in."""
    for m in re.finditer(r"^(\s+)([\w *]*?\b((?:var|temp)_([rf])(\d+)(?:_\d+)?));$", text, re.M):
        if m.group(2).startswith("register"):
            continue
        reg = f"r{m.group(5)}" if m.group(4) == "r" else f"fr{m.group(5)}"
        yield text[:m.start()] + f'{m.group(1)}register {m.group(2)} asm("{reg}");' + text[m.end():]
    for m in re.finditer(r"^(\s+)register ([^;\n]+?) asm\(\"\w+\"\);$", text, re.M):
        yield text[:m.start()] + f"{m.group(1)}{m.group(2)};" + text[m.end():]


def barrier_moves(text, fn):
    """A memory barrier between statements pins their order. A matching aid, so only used late."""
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return
    start, end = span
    for i in range(start + 1, end - 1):
        if is_statement(lines[i]) and lines[i].rstrip().endswith(";") and "__asm__" not in lines[i]:
            yield "\n".join(lines[:i + 1] + [" " * indent(lines[i]) + '__asm__ volatile("" ::: "memory");'] + lines[i + 1:])


def callee_moves(text, fn):
    """Prototypes: an ignored return value and the position of floats both change argument setup."""
    head = text[:text.find(f"{fn}(")] if f"{fn}(" in text else text
    for m in re.finditer(r"^(void|s32|f32|void \*)( ?)(\w+)\((.*)\);$", head, re.M):
        kind, name, params = m.group(1), m.group(3), m.group(4)
        if kind == "void":
            yield text[:m.start()] + f"s32 {name}({params});" + text[m.end():]
        elif kind == "s32":
            yield text[:m.start()] + f"void {name}({params});" + text[m.end():]
        pieces = [p.strip() for p in params.split(",")]
        ints = sum(not p.startswith(("f32", "f64")) for p in pieces)
        floats = len(pieces) - ints
        if floats and ints and pieces != ["void"]:
            for layout in dict.fromkeys(["i" * i + "f" * floats + "i" * (ints - i) for i in range(ints + 1)] + ["f" + "i" * ints + "f" * (floats - 1)]):
                new = auto.apply_layout(text, fn, name, layout)
                if new != text:
                    yield new


def typed_tables(text, fn):
    """Declare tables with their element type: indexing a cast byte pointer flips lwzx's operands."""
    sizes = {"u8": 1, "s8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
    new = text
    for m in re.finditer(r"\(\(void \(\*\*\)\(void \*\)\)(lbl_[0-9A-F]+)\)\[", text):
        name = m.group(1)
        new = new.replace(m.group(0), f"{name}[")
        new = re.sub(rf"^extern u8 {name}\[\];$", f"extern void (*{name}[])(void *);", new, flags=re.M)
    if new != text:
        yield new
    for m in re.finditer(r"\*\((\w+) \*\)\(\(u8 \*\)(lbl_[0-9A-F]+) \+ \((.+?) \* (\w+)\)\)", text):
        kind, name, index, scale = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        if sizes.get(kind) != scale or not balanced(index):
            continue
        changed = text[:m.start()] + f"{name}[{index}]" + text[m.end():]
        changed = re.sub(rf"^extern u8 {name}\[\];$", f"extern {kind} {name}[];", changed, flags=re.M)
        yield changed


def param_local(text, fn):
    """Copy a parameter into a local, which the allocator treats differently from the parameter."""
    sig = re.search(rf"\b{fn}\(([^)]*)\) \{{\n", text)
    if not sig or sig.group(1).strip() in ("", "void"):
        return
    for m in re.finditer(r"(s32|void \*|u8 \*) ?(arg\d+)", sig.group(1)):
        kind, name = m.group(1), m.group(2)
        body = re.sub(rf"\b{name}\b", "copy", text[sig.end():])
        yield text[:sig.end()] + f"    {kind} copy = {name};\n" + body


def find_calls(text, start):
    """(name, index of '(', index of ')', argument list) for each call after start."""
    calls = []
    for m in re.finditer(r"(?<![\w.])([A-Za-z_]\w*)\(", text[start:]):
        name = m.group(1)
        if name in ("if", "while", "for", "switch", "return", "sizeof", "asm", "__asm__"):
            continue
        at = start + m.end()
        depth, i = 1, at
        while depth and i < len(text):
            depth += (text[i] == "(") - (text[i] == ")")
            i += 1
        calls.append((name, at, i - 1, auto.split_args(text[at:i - 1])))
    return calls


def locals_of(text, fn):
    """Names of the parameters and locals of fn, and each one's declared type."""
    found = {}
    sig = re.search(rf"\b{fn}\(([^)]*)\)", text)
    if sig:
        for piece in sig.group(1).split(","):
            m = re.search(r"^\s*(.*?)\b(\w+)\s*$", piece)
            if m and m.group(1).strip():
                found[m.group(2)] = m.group(1).strip()
    start = sig.end() if sig else 0
    for line in text[start:].split("\n"):
        m = re.match(r"^\s+(?:register\s+)?((?:const\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s*(\w+)(?:\s+asm\(\"\w+\"\))?(?: = [^;]*)?;$", line)
        if m and m.group(1) not in ("return", "goto", "else"):
            found[m.group(2)] = m.group(1)
    return found


def call_moves(text, fn):
    """m2c reads argument registers badly: try other locals as arguments, and one more or one fewer."""
    start = text.find(f"{fn}(")
    sig_end = text.find("{", start)
    names = list(locals_of(text, fn))
    if "lbl_802C6280" in text:
        names.append("&lbl_802C6280")
    for name, opening, closing, args in find_calls(text, sig_end):
        for i, arg in enumerate(args):
            if len(arg) > 40 and not arg.startswith("(*("):
                continue
            for other in names:
                if other != arg:
                    new = args[:i] + [other] + args[i + 1:]
                    yield text[:opening] + ", ".join(new) + text[closing:]
        proto = re.compile(rf"^(\S[^\n]*\b{name})\((.*)\);$", re.M)
        if not proto.search(text[:start]):
            continue
        def with_args(new_args, new_params):
            body = text[:opening] + ", ".join(new_args) + text[closing:]
            return proto.sub(lambda m: f"{m.group(1)}({', '.join(new_params) or 'void'});", body, count=1)
        params = [p.strip() for p in proto.search(text[:start]).group(2).split(",") if p.strip() not in ("", "void")]
        if args and params:
            yield with_args(args[:-1], params[:-1])
            yield with_args(args[1:], params[1:])
        for extra in ["0", "1"] + names[:6]:
            yield with_args(args + [extra], params + ["s32"])
        for extra in names[:4]:
            yield with_args([extra] + args, ["void *"] + params)


def switch_moves(text, fn):
    """A hidden empty case reshapes the compare tree. Early returns in cases may really be breaks."""
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return
    start, end = span
    for i in range(start + 1, end):
        if not re.match(r"^\s+switch \(.*\) \{$", lines[i]):
            continue
        d = indent(lines[i])
        close = next((j for j in range(i + 1, end) if indent(lines[j]) == d and lines[j].strip() == "}"), None)
        if close is None:
            continue
        pad = " " * d
        values = [int(x, 0) for x in re.findall(r"^\s+case (-?\w+):$", "\n".join(lines[i:close]), re.M) if re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", x)]
        if values:
            extras = {min(values) - 1, max(values) + 1, max(values) + 2}
            # Case values can span millions: building that range once used 8 GB.
            if max(values) - min(values) <= 64:
                extras |= set(range(min(values), max(values))) - set(values)
            for value in sorted(extras):
                yield "\n".join(lines[:close] + [f"{pad}case {value}:", f"{pad}    break;"] + lines[close:])
                yield "\n".join(lines[:i + 1] + [f"{pad}case {value}:", f"{pad}    break;"] + lines[i + 1:])
        block = lines[i:close]
        if any(l.strip() == "return;" for l in block):
            changed = [l.replace("return;", "break;") if l.strip() == "return;" else l for l in block]
            yield "\n".join(lines[:i] + changed + lines[close:])
        if not any(l.strip() == "default:" for l in block):
            yield "\n".join(lines[:close] + [f"{pad}default:", f"{pad}    break;"] + lines[close:])


def default_moves(text):
    """`v = A; if (c) { v = B; }` and an if/else on both arms keep values in different registers."""
    pattern = re.compile(r"^( +)(\S[^\n]*) = ([^;\n]+);\n\1if \((.*)\) \{\n\1    \2 = ([^;\n]+);\n\1\}$", re.M)
    for m in pattern.finditer(text):
        pad, target, first, cond, second = m.groups()
        yield text[:m.start()] + f"{pad}if ({cond}) {{\n{pad}    {target} = {second};\n{pad}}} else {{\n{pad}    {target} = {first};\n{pad}}}" + text[m.end():]
        yield text[:m.start()] + f"{pad}if ({negate(cond)}) {{\n{pad}    {target} = {first};\n{pad}}} else {{\n{pad}    {target} = {second};\n{pad}}}" + text[m.end():]
    pattern = re.compile(r"^( +)if \((.*)\) \{\n\1    (\S[^\n]*) = ([^;\n]+);\n\1\} else \{\n\1    \3 = ([^;\n]+);\n\1\}$", re.M)
    for m in pattern.finditer(text):
        pad, cond, target, first, second = m.groups()
        yield text[:m.start()] + f"{pad}{target} = {second};\n{pad}if ({cond}) {{\n{pad}    {target} = {first};\n{pad}}}" + text[m.end():]
        yield text[:m.start()] + f"{pad}{target} = {first};\n{pad}if ({negate(cond)}) {{\n{pad}    {target} = {second};\n{pad}}}" + text[m.end():]


def block_local_moves(text, fn):
    """Hold a global pointer in a local for a run of statements: a stray byte store would force a reload."""
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return
    start, end = span
    names = set(re.findall(r"\(u8 \*\)(lbl_[0-9A-F]+) \+ 0x", text)) - set(re.findall(r"extern u8 (lbl_[0-9A-F]+)\[\]", text))
    for name in names:
        uses = [i for i in range(start + 1, end) if name in lines[i] and lines[i].rstrip().endswith(";")]
        for x, first in enumerate(uses):
            for last in uses[x + 1:x + 4]:
                new = list(lines)
                for i in range(first, last + 1):
                    new[i] = new[i].replace(f"(u8 *){name}", "(u8 *)held")
                new[first:first] = [" " * indent(lines[first]) + f"held = {name};"]
                new[start + 1:start + 1] = ["    void *held;"]
                yield "\n".join(new)


POINTEE = {"s32 *": 4, "u32 *": 4, "f32 *": 4, "void **": 4, "s16 *": 2, "u16 *": 2}


def scale_moves(text, fn):
    """m2c writes offsets on typed pointers in bytes, but C scales them."""
    kinds = locals_of(text, fn)
    for name, kind in kinds.items():
        size = POINTEE.get(kind.replace(" ", "").replace("*", " *", 1))
        if not size:
            continue
        for m in re.finditer(rf"\b{name} (\+=?|-=?) (0x[0-9A-Fa-f]+|\d+)\b", text):
            value = int(m.group(2), 0)
            if value % size == 0:
                yield text[:m.start(2)] + str(value // size) + text[m.end(2):]


def index_moves(text):
    """`*(T *)(base + i * sizeof(T))` as `((T *)base)[i]`; indexing also puts the base first in lwzx."""
    sizes = {"u8": 1, "s8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
    for m in re.finditer(r"\*\((\w+) \*\)\(\(u8 \*\)(\w+) \+ (?:0x0 \+ )?\((.+?) \* (0x[0-9A-Fa-f]+|\d+)\)\)", text):
        kind, base, index, scale = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        if sizes.get(kind) == scale and balanced(index):
            yield text[:m.start()] + f"(({kind} *){base})[{index}]" + text[m.end():]
    for m in re.finditer(r"\*\((\w+) \*\)\(\(u8 \*\)(\w+) \+ (\w+)\)", text):
        kind, base, index = m.groups()
        if kind in sizes and sizes[kind] == 1:
            yield text[:m.start()] + f"(({kind} *){base})[{index}]" + text[m.end():]


def volatile_moves(text):
    """Volatile memory isn't folded into `lwz sym@l(r9)`: the base stays in a register (fn_801225FC)."""
    for name in set(re.findall(r"\b(lbl_[0-9A-F]+)\b", text)):
        new = re.sub(rf"\*\((\w+) \*\)\((\(u8 \*\))?{name} \+", lambda m: f"*(volatile {m.group(1)} *)({m.group(2) or ''}{name} +", text)
        if new != text:
            yield new
        decl = re.search(rf"^extern (\w+) (\*?){name}(\[\])?;$", text, re.M)
        if decl and decl.group(1) != "volatile":
            yield text[:decl.start(1)] + "volatile " + text[decl.start(1):]
    for m in re.finditer(r"\(\*\((\w+) \*\)\(\(u8 \*\)(lbl_[0-9A-F]+) \+ 0x", text):
        yield text[:m.start(1)] + "volatile " + text[m.start(1):]


def struct_array_moves(text):
    """A real array of structs keeps `base + field offset` in its own register; pointer math folds it."""
    assigns = dict(re.findall(r"^\s+(temp_\w+) = ([^;\n]+);$", text, re.M))
    flat = text
    for _ in range(2):
        for name, value in assigns.items():
            flat = re.sub(rf"\(u8 \*\){name}\b", f"(u8 *)({value})", flat)
            flat = re.sub(rf"(?<=\+ ){name}\b", f"({value})", flat)
    pattern = re.compile(r"\*\((\w+) \*\)\(\(u8 \*\)\((lbl_[0-9A-F]+) \+ (0x[0-9A-F]+|\d+)\) \+ \(\(?(.+?) \* (0x[0-9A-F]+|\d+)\)?\)\)")
    sizes = {"u8": 1, "s8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
    for m in pattern.finditer(flat):
        kind, name, offset, index, stride = m.group(1), m.group(2), int(m.group(3), 0), m.group(4), int(m.group(5), 0)
        if kind not in sizes or offset + sizes[kind] > stride or not balanced(index):
            continue
        rest = stride - offset - sizes[kind]
        fields = (f"u8 before[{offset}]; " if offset else "") + f"{kind} field;" + (f" u8 after[{rest}];" if rest else "")
        typedef = f"typedef struct {{ {fields} }} Element_{name};\n"
        access = f"((Element_{name} *){name})[{index}].field"
        new = pattern.sub(lambda x: access if x.group(2) == name else x.group(0), flat)
        open_at = re.search(r"^[\w *]*\bfn_[0-9A-F]+\(.*\{$", new, re.M)
        if open_at:
            yield new[:open_at.start()] + typedef + new[open_at.start():]


def induction_moves(text, fn):
    """The compiler turns `p[i]` into pointer stepping and m2c copies that. Write the index back."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        if line.strip() != "do {":
            continue
        d = indent(line)
        close = next((j for j in range(i + 1, len(lines)) if indent(lines[j]) == d and lines[j].strip().startswith("} while (")), None)
        if close is None:
            continue
        cond = lines[close].strip()[len("} while ("):-2]
        pad, inner = " " * d, " " * (d + 4)
        body = lines[i + 1:close]
        count = re.fullmatch(r"(\w+) != 0", cond)
        steps = {}
        for b in body:
            m = re.fullmatch(r"\s+(\w+) \+= (0x[0-9A-Fa-f]+|\d+);", b)
            if m and indent(b) == d + 4:
                steps[m.group(1)] = int(m.group(2), 0)
        setups = {}
        for k in range(i - 1, max(i - 10, -1), -1):
            m = re.fullmatch(r"\s+(\w+) = ([^;]+);", lines[k])
            if m and indent(lines[k]) == d:
                setups.setdefault(m.group(1), (k, m.group(2)))
            elif lines[k].strip() and indent(lines[k]) != d:
                break
        counter, header, removed = None, None, set()
        if count and f"{inner}{count.group(1)} -= 1;" in body and count.group(1) in setups:
            counter = "index"
            at, value = setups[count.group(1)]
            header = f"for (index = 0; index < {value}; index++) {{"
            removed = {at, f"{inner}{count.group(1)} -= 1;"}
        else:
            bound = re.fullmatch(r"\(?(?:\(\w+\) )?(\w+)\)? (<=?|!=) (.+)", cond)
            if bound and steps.get(bound.group(1)) == 1 and setups.get(bound.group(1), (0, ""))[1] == "0":
                counter = bound.group(1)
                header = f"for ({counter} = 0; {cond}; {counter}++) {{"
                removed = {setups[counter][0], f"{inner}{counter} += 1;"}
        if not counter:
            continue
        walkers = [(name, step) for name, step in steps.items() if name != counter and name in setups]
        if not walkers:
            continue
        kinds = locals_of(text, fn)
        new_body = [b for b in body if b not in removed]
        new_lines = [l for k, l in enumerate(lines[:i]) if k not in removed]
        for name, step in walkers:
            at, value = setups[name]
            new_lines = [l for l in new_lines if l != lines[at]]
            new_body = [b for b in new_body if b != f"{inner}{name} += {step};" and b.strip() != f"{name} += {hex(step)};" and b.strip() != f"{name} += {step};"]
            base = None if value == "0" else value
            joined = "\n".join(new_body)
            sizes = {"u8": 1, "s8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}
            def replace(m):
                kind, other = m.group(1), m.group(2)
                if sizes.get(kind) == step and base is None:
                    return f"(({kind} *){other})[{counter}]"
                return f"*({kind} *)((u8 *){other} + ({counter} * {step}))"
            if base is None:
                joined = re.sub(rf"\*\((\w+) \*\)\(\(u8 \*\){name} \+ (\w+)\)", replace, joined)
                joined = re.sub(rf"\*\((\w+) \*\)\((\w+) \+ {name}\)", replace, joined)
            else:
                scale = POINTEE.get(kinds.get(name, "").replace(" ", "").replace("*", " *", 1), 1)
                offset = f"({counter} * {step * scale})"
                joined = re.sub(rf"\b\*{name}\b", f"*({kinds.get(name, 's32 *')})((u8 *)({base}) + {offset})", joined)
                joined = re.sub(rf"\(u8 \*\){name}\b", f"((u8 *)({base}) + {offset})", joined)
                joined = re.sub(rf"\b{name}\b", f"((u8 *)({base}) + {offset})", joined)
            new_body = joined.split("\n")
        decl = "    s32 index;\n" if counter == "index" else ""
        result = "\n".join(new_lines + [pad + header] + new_body + [pad + "}"] + lines[close + 1:])
        if decl:
            brace = result.find("{\n", result.find(f"{fn}("))
            result = result[:brace + 2] + decl + result[brace + 2:]
        yield result


RAW_FIELD = re.compile(r"\(\*\((u8|s8|u16|s16|s32|u32|f32) \*\)\(\(u8 \*\)(\w+|\(\(View\w+ \*\)\w+\)->v\w+) \+ 0x([0-9A-F]+)\)\)")
FIELD_SIZE = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "s32": 4, "u32": 4, "f32": 4}


def structify(text, fn):
    """Turn raw `*(T *)((u8 *)p + N)` accesses into struct fields. Going through a byte pointer
    defeats the compiler's alias analysis, so it reloads pointers the original kept in a register."""
    views, names = {}, {}
    for _ in range(3):
        changed = False
        def replace(m):
            nonlocal changed
            kind, base, offset = m.group(1), m.group(2), int(m.group(3), 16)
            view = names.setdefault(base, f"View{len(names)}")
            fields = views.setdefault(view, {})
            size = FIELD_SIZE[kind]
            if offset % size or fields.get(offset, kind) != kind:
                return m.group(0)
            if any(o != offset and o < offset + size and offset < o + FIELD_SIZE[k] for o, k in fields.items()):
                return m.group(0)
            fields[offset] = kind
            changed = True
            return f"(({view} *){base})->v{offset:X}"
        text = RAW_FIELD.sub(replace, text)
        if not changed:
            break
    declared = []
    for view, fields in views.items():
        if not fields:
            continue
        body, at = [], 0
        for offset in sorted(fields):
            if offset > at:
                body.append(f"u8 pad{at:X}[0x{offset - at:X}];")
            body.append(f"{fields[offset]} v{offset:X};")
            at = offset + FIELD_SIZE[fields[offset]]
        declared.append(f"typedef struct {view} {{ {' '.join(body)} }} {view};\n")
    if not declared:
        return text
    lines = text.split("\n")
    span = function_span(lines, fn)
    if not span:
        return text
    at = sum(len(l) + 1 for l in lines[:span[0]])
    return text[:at] + "".join(declared) + text[at:]


TRANSFORMS = [auto.early_returns, auto.flip_tail, auto.literal_floats, auto.plain_compares, auto.inline_switch,
              auto.widen_u16, auto.pointer_steps, auto.next_in_r0, auto.table_local, auto.bind_registers,
              auto.array_index, auto.value_passed, auto.index_first]


def neighbors(text, fn, asm, want, late, rng):
    """All one-edit variants, shuffled within each kind of edit and then taken in turn from each
    kind, so a kind with many variants can't use up the budget before the others get a try."""
    single = [transform(text) for transform in TRANSFORMS]
    single.append(auto.pass_args(text, fn))
    single.append(auto.pass_first(text, fn, asm))
    single.append(auto.base_local(text, fn))
    single.append(auto.local_global(text, fn, "lbl_803381B0", "Game *", "game"))
    if "lbl_802C6280" in text:
        single.append(auto.local_global(text, fn, "lbl_802C6280", "GameEntity *", "player"))
    single.append(structify(text, fn))
    kinds = [single]
    makers = [lambda: order_moves(text, fn), lambda: type_moves(text, fn), lambda: cast_moves(text, fn), lambda: field_moves(text, want),
              lambda: temp_moves(text, fn), lambda: update_moves(text, fn), lambda: branch_moves(text, fn), lambda: compare_moves(text),
              lambda: loop_moves(text), lambda: binding_moves(text, fn), lambda: callee_moves(text, fn), lambda: typed_tables(text, fn),
              lambda: param_local(text, fn), lambda: call_moves(text, fn), lambda: switch_moves(text, fn), lambda: default_moves(text),
              lambda: block_local_moves(text, fn), lambda: scale_moves(text, fn), lambda: index_moves(text), lambda: volatile_moves(text),
              lambda: struct_array_moves(text), lambda: induction_moves(text, fn)]
    if late:
        makers.append(lambda: barrier_moves(text, fn))
    for make in makers:
        try:
            kinds.append(list(make()))
        except Exception:
            pass
    for kind in kinds:
        rng.shuffle(kind)
    order = []
    while any(kinds):
        for kind in kinds:
            if kind:
                order.append(kind.pop())
    return order


def search(job):
    fn, asm, context, budget, seconds = job
    seeds = seeds_for(fn, asm, context)
    if not seeds:
        return fn, None, -1.0, 0, 0
    want = wanted(asm, fn, strict_check.symbols().by_name[fn][1])
    score = Scorer(want)
    rng = random.Random(fn)
    seen = {}
    compiles = 0
    deadline = time.time() + seconds

    def evaluate(text):
        nonlocal compiles
        if text in seen:
            return seen[text]
        compiles += 1
        try:
            got = compile_fast(fn, text)
            value = score(got)
            if got is not None and len(got) == len(want):
                # Real words decide: the text comparison can't see targets, and a bug in it can hide a match.
                if strict_check.verify_object(fn, f"{workdir()}/x.o").ok:
                    value = 2.0
                elif value >= 2.0:
                    # Every instruction is right, but a target or constant isn't. Keep looking from here.
                    value = 1.5
        except Exception:
            value = -1.0
        seen[text] = value
        return value

    best_text, best_score = None, -1.0
    counter = 0
    heap = []
    for text in dict.fromkeys(seeds):
        value = evaluate(text)
        if value > best_score:
            best_text, best_score = text, value
        if value >= 0:
            counter += 1
            heap.append((-value, counter, text, None))
        if value >= 2.0:
            return fn, text, value, compiles, len(want)
    heapq.heapify(heap)
    heap = heapq.nsmallest(6, heap)
    heapq.heapify(heap)
    while heap and compiles < budget and time.time() < deadline:
        neg, _, text, pending = heapq.heappop(heap)
        value = -neg
        if pending is None:
            try:
                pending = [t for t in neighbors(text, fn, asm, want, value > 0.8, rng) if t and t not in seen]
            except Exception:
                pending = []
            pending.reverse()
        improved = False
        while pending and compiles < budget and time.time() < deadline:
            candidate = pending.pop()
            if candidate in seen:
                continue
            result = evaluate(candidate)
            if result >= 2.0:
                return fn, candidate, result, compiles, len(want)
            if result > best_score:
                best_text, best_score = candidate, result
            if result > value:
                counter += 1
                heapq.heappush(heap, (-result, counter, candidate, None))
                improved = True
                break
            if result >= value - 0.005 and result >= 0:
                # A sideways step can open up a move that needs two edits.
                counter += 1
                heapq.heappush(heap, (-(result - 0.01), counter, candidate, None))
        if pending and improved:
            counter += 1
            heapq.heappush(heap, (-value, counter, text, pending))
        if len(heap) > 400:
            heap = heapq.nsmallest(200, heap)
            heapq.heapify(heap)
    return fn, best_text, best_score, compiles, len(want)


def verified(fn, text, asm):
    """The real compiler driver has to agree before a candidate counts."""
    with tempfile.TemporaryDirectory() as td:
        path = Path(td) / f"{fn}.c"
        path.write_text(text)
        result = strict_check.verify_source(fn, path)
    return result is not None and result.ok


def seeds_for(fn, asm, context):
    seeds = []
    for saved in (SEARCH / f"{fn}.c", ROOT / "parked" / f"{fn}.c", ROOT / "parked/search" / f"{fn}.c"):
        if saved.exists():
            seeds.append(saved.read_text())
    try:
        seeds += auto.base_candidates(fn, asm, context)[:16]
    except Exception:
        pass
    seeds = [vector_arguments(without_known_prototypes(s)) for s in seeds if s]
    seeds += [structify(s, fn) for s in seeds[:8]]
    return [s for s in seeds if s]


def main():
    global SCRATCH
    parser = argparse.ArgumentParser()
    parser.add_argument("maxbytes", type=int)
    parser.add_argument("lo", nargs="?", default=f"{game.GAME_CODE[0]:X}")
    parser.add_argument("hi", nargs="?", default=f"{game.GAME_CODE[1]:X}")
    parser.add_argument("--min", type=int, default=0)
    parser.add_argument("--budget", type=int, default=0, help="compiles per function (default scales with size)")
    parser.add_argument("--seconds", type=int, default=180, help="time limit per function")
    parser.add_argument("--workers", type=int, default=3)
    parser.add_argument("--only", default="")
    args = parser.parse_args()
    SEARCH.mkdir(parents=True, exist_ok=True)
    auto.AUTO.mkdir(parents=True, exist_ok=True)
    context = auto.prepare_context()
    auto.ALL_ASM.update(auto.unlinked_asm())
    only = set(args.only.split(",")) if args.only else None
    for fn in only or ():
        auto.ALL_ASM[fn] = decomp.function_asm(fn)  # it may be linked already
    auto.load_signatures()
    auto.load_floats()
    rejected = set(auto.REJECTED.read_text().split()) if auto.REJECTED.exists() else set()
    lo, hi = int(args.lo, 16), int(args.hi, 16)
    SCRATCH = tempfile.mkdtemp(prefix="vjsearch", dir="/dev/shm" if os.path.isdir("/dev/shm") else None)
    jobs = []
    for fn, asm in auto.ALL_ASM.items():
        size = len(auto.instructions(asm)) * 4
        if only is not None:
            if fn not in only:
                continue
        elif not lo <= int(fn[3:], 16) < hi or not args.min <= size <= args.maxbytes or fn in rejected:
            continue
        if (auto.AUTO / f"{fn}.c").exists():
            if only is not None:
                print(f"{fn} has a match already: build/wip/auto/{fn}.c")
            continue
        jobs.append((size, fn, asm))
    jobs.sort()
    print(f"{len(jobs)} functions, {sum(j[0] for j in jobs)} bytes", flush=True)
    matched = total = done = 0
    began = time.time()
    scores = SEARCH / "scores.tsv"
    known = {}
    if scores.exists():
        for line in scores.read_text().splitlines():
            parts = line.split("\t")
            if len(parts) >= 3:
                known[parts[0]] = line
    try:
        with ProcessPoolExecutor(max_workers=args.workers, initializer=init_worker, initargs=(SCRATCH,)) as pool:
            futures = {}
            for size, fn, asm in jobs:
                budget = args.budget or 300 + 8 * (size // 4)
                futures[pool.submit(search, (fn, asm, str(context), budget, args.seconds))] = (fn, size, asm)
            for future in as_completed(futures):
                fn, size, asm = futures[future]
                done += 1
                try:
                    _, text, value, compiles, count = future.result()
                except (Exception, decomp.CompilerHung) as e:
                    print(f"{fn}: failed: {e}", flush=True)
                    continue
                total += compiles
                if text is None:
                    continue
                if value >= 2.0 and verified(fn, text, asm):
                    (auto.AUTO / f"{fn}.c").write_text(text)
                    (SEARCH / f"{fn}.c").unlink(missing_ok=True)
                    known.pop(fn, None)
                    matched += 1
                    print(f"[{done}/{len(futures)}] {fn} {size} B MATCH after {compiles} tries, {matched} so far", flush=True)
                else:
                    (SEARCH / f"{fn}.c").write_text(text)
                    known[fn] = f"{fn}\t{size}\t{value:.4f}\t{count}"
                    if value >= 1.5:
                        path = SEARCH / f"{fn}.c"
                        result = strict_check.verify_source(fn, path)
                        reason = result.problems[0] if result and result.problems else "compiler driver disagrees"
                        with (SEARCH / "blocked.tsv").open("a") as f:
                            f.write(f"{fn}\t{size}\t{reason}\n")
                        print(f"[{done}/{len(futures)}] {fn} {size} B instructions match, blocked: {reason}", flush=True)
                    if done % 25 == 0:
                        rate = total / max(time.time() - began, 1)
                        print(f"[{done}/{len(futures)}] {matched} matched, {rate:.0f} compiles/s", flush=True)
                        scores.write_text("\n".join(sorted(known.values())) + "\n")
    finally:
        scores.write_text("\n".join(sorted(known.values())) + "\n")
        shutil.rmtree(SCRATCH, ignore_errors=True)
    print(f"matched {matched} of {done}; {total} compiles in {time.time() - began:.0f} s", flush=True)


def init_worker(scratch):
    global SCRATCH
    SCRATCH = scratch
    # A runaway candidate should fail in its own worker, not take the desktop's memory.
    resource.setrlimit(resource.RLIMIT_AS, (WORKER_MEMORY_LIMIT, WORKER_MEMORY_LIMIT))


if __name__ == "__main__":
    main()
