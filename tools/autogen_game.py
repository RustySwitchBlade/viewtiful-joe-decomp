#!/usr/bin/env python3
"""Mechanically decompile small game functions, for the many that need no human judgment.

  python3 tools/autogen_game.py gen MAXBYTES [LO HI]   write candidates that instruction-match
                                                       to build/wip/auto/ (hex addresses)
  python3 tools/autogen_game.py family                 reuse linked sources (and any in
                                                       parked/exemplars) for unlinked
                                                       functions of the same instruction shape
  python3 tools/autogen_game.py land COUNT [BATCH] [--commit]
                                                       link up to COUNT candidates, keeping a batch
                                                       only when main.dol matches; --commit also
                                                       commits each batch to git

Candidates come from templates (empty functions, state dispatchers, one-byte setters) or from m2c
output with its unknown types replaced. Unknown fields become raw offsets using the width of the
original load or store, so these sources are correct but not meaningful: rename them when a
function gets real attention. A failing batch is halved to find the unit responsible, which is
recorded in build/wip/auto/rejected.txt and not retried.
"""
import glob
import hashlib
import re
import signal
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import game
import strict_check

AUTO = ROOT / "build/wip/auto"
REJECTED = AUTO / "rejected.txt"
SPLITS = game.SPLITS
CONFIG = game.CONFIGURE
LOG = AUTO / "last_build.log"
# These need hand work or share constant pools with a neighbour.
SKIP = {p.stem for p in (ROOT / "parked").glob("fn_*.c")} | {p.stem for p in (ROOT / "build/wip").glob("fn_*.c")}
FIELDS = {"0x90": "kind90", "0x91": "state91", "0x92": "state92", "0x95": "state95"}
WIDTH = {"lbz": "u8", "stb": "u8", "lhz": "u16", "sth": "u16", "lha": "s16", "lwz": "s32", "stw": "s32",
         "lfs": "f32", "stfs": "f32", "lfd": "f64", "stfd": "f64"}


def linked_ranges():
    """Code that comes from a source: the units of splits.txt that configure.py marks Matching."""
    matching = set(re.findall(r'Object\(\s*Matching\s*,\s*"([^"]+)"', CONFIG.read_text()))
    ranges = strict_check.unit_ranges()
    return [(start, end) for section in (".init", ".text") for start, end, unit in ranges.get(section, ()) if unit in matching]


def all_asm():
    """{name: original assembly} of every function with an address for a name. Reads all of the game's
    assembly; for one function decomp.function_asm is faster."""
    found = {}
    for path in glob.glob(str(game.BUILT / "asm/**/*.s"), recursive=True):
        for m in re.finditer(r"^\.fn (fn_[0-9A-F]+),.*?^\.endfn \1$", Path(path).read_text(), re.S | re.M):
            found[m.group(1)] = m.group(0) + "\n"
    return found


def unlinked_asm():
    """The same, for the functions that still have to be matched."""
    ranges = linked_ranges()
    return {fn: asm for fn, asm in all_asm().items() if not any(start <= int(fn[3:], 16) < end for start, end in ranges)}


def instructions(asm):
    lines = (re.sub(r"/\*.*?\*/", "", l).strip() for l in asm.splitlines()[1:-1])
    return [l for l in lines if l and not l.endswith(":")]


def template(fn, ins):
    if ins == ["blr"]:
        return f"void {fn}(void) {{\n}}\n"
    if len(ins) == 3 and ins[0] == "li r0, 0x1" and ins[1] == "stb r0, 0x90(r3)" and ins[2] == "blr":
        return f'#include "game_entity.h"\n\nvoid {fn}(GameEntity* entity) {{\n    entity->kind90 = 1;\n}}\n'
    if len(ins) == 14 and ins[9] == "blrl":
        m = re.fullmatch(r"lbz r0, (0x[0-9a-f]+)\(r3\)", ins[3])
        t = re.fullmatch(r"lis r9, (lbl_[0-9A-F]+)@ha", ins[4])
        if m and t and m.group(1) in FIELDS:
            table, field = t.group(1), FIELDS[m.group(1)]
            return (f'#include "game_entity.h"\n\nextern void (*{table}[])(GameEntity*);\n\n'
                    f"void {fn}(GameEntity* entity) {{\n    {table}[entity->{field}](entity);\n}}\n")
    return None


INDEXED = {"lbzx": "u8", "stbx": "u8", "lhzx": "u16", "sthx": "u16", "lhax": "s16", "lwzx": "s32", "stwx": "s32",
           "lfsx": "f32", "stfsx": "f32", "lfdx": "f64", "stfdx": "f64"}
ALL_ASM = {}
RAW_ASM = {}
DEFINED = {}


def load_signatures():
    """Parameter lists of functions already written in C, for working out what a call passes."""
    for path in (ROOT / "src/game").glob("*.c"):
        for m in re.finditer(r"^[\w *]*?\b(fn_[0-9A-F]+)\(([^)]*)\)\s*\{", path.read_text(), re.M):
            params = [] if m.group(2).strip() in ("", "void") else [x.strip() for x in m.group(2).split(",")]
            DEFINED[m.group(1)] = (sum(not re.match(r"f32|f64", x) for x in params),
                                   sum(bool(re.match(r"f32|f64", x)) for x in params))


def parameters(name, seen=()):
    """(int count, float count) a function reads from its argument registers, or None if unknown."""
    if name in DEFINED:
        return DEFINED[name]
    if name not in ALL_ASM or name in seen:
        return None
    written, ints, floats = set(), set(), set()
    for ins in instructions(ALL_ASM[name]):
        op, _, rest = ins.partition(" ")
        regs = re.findall(r"\b([rf])(\d+)\b", re.sub(r"\b(?:fn|lbl)_\w+", "", rest))
        if op in ("bl", "b") and rest.startswith("fn_") or op in ("bl", "b") and not rest.startswith("."):
            inner = parameters(rest, seen + (name,))
            if inner is None:
                break
            ints |= {f"r{3 + i}" for i in range(inner[0])} - written
            floats |= {f"f{1 + i}" for i in range(inner[1])} - written
            if op == "b":
                break
            written |= {f"r{i}" for i in range(3, 11)} | {f"f{i}" for i in range(1, 9)}
            continue
        if op == "blr":
            break
        store = re.match(r"st|cmp|fcmp|mt|bc?\b|tw", op) is not None
        for i, (kind, num) in enumerate(regs):
            reg = kind + num
            if i == 0 and not store:
                continue
            if reg not in written and (3 <= int(num) <= 10 if kind == "r" else 1 <= int(num) <= 8):
                (ints if kind == "r" else floats).add(reg)
        if regs and not store:
            written.add(regs[0][0] + regs[0][1])
    highest = lambda found, first: max([int(r[1:]) - first + 1 for r in found], default=0)
    return highest(ints, 3), highest(floats, 1)


def split_args(text):
    args, depth, cur = [], 0, ""
    for ch in text:
        depth += ch in "([" 
        depth -= ch in ")]"
        if ch == "," and depth == 0:
            args.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        args.append(cur.strip())
    return args


def is_float(arg, body):
    if re.search(r"^\(?\*?\(?f32|\bfarg\d|^(temp|var)_f\d", arg) or arg.startswith("(*(f32"):
        return True
    m = re.match(r"(lbl_[0-9A-F]+)\[0\]$", arg)
    return bool(m and re.search(rf"extern f(32|64) {m.group(1)}\[\]", body))


def fix_calls(body, fn, extra=0):
    """Rewrite calls and their prototypes to the parameters the callee really has."""
    has_arg0 = re.search(rf"\b{fn}\([^)]*\barg0\b", body) is not None
    for callee in set(re.findall(r"^\S.*?\b(\w+)\(.*\);$", body, re.M)):
        counts = parameters(callee)
        if counts is None:
            continue
        ints, floats = counts[0] + extra, counts[1]
        decl = re.search(rf"^(\S.*?\b{callee})\(.*\);$", body, re.M)
        if not decl:
            continue
        params = ["s32"] * ints + ["f32"] * floats
        body = body[:decl.start()] + f"{decl.group(1)}({', '.join(params) or 'void'});" + body[decl.end():]
        out, pos = "", body.index(f"{fn}(") if f"{fn}(" in body else 0
        out = body[:pos]
        rest = body[pos:]
        while True:
            m = re.search(rf"(?<!\w){callee}\(", rest)
            if not m:
                break
            start, depth, i = m.end(), 1, m.end()
            while depth and i < len(rest):
                depth += (rest[i] == "(") - (rest[i] == ")")
                i += 1
            args = split_args(rest[start:i - 1])
            int_args = [a for a in args if not is_float(a, body)]
            float_args = [a for a in args if is_float(a, body)]
            if len(int_args) < ints and has_arg0 and "arg0" not in int_args[:1]:
                int_args = ["arg0"] + int_args
            int_args = int_args[:ints] + ["0"] * (ints - len(int_args))
            float_args = float_args[:floats] + ["0.0f"] * (floats - len(float_args))
            out += rest[:start] + ", ".join(int_args + float_args) + ")"
            rest = rest[i:]
        body = out + rest
    return body


def primary_start(code, end):
    """Start of the postfix expression ending just before code[end]."""
    i = end
    while i > 0:
        if code[i - 1] in ")]":
            close, opener, depth = code[i - 1], "(" if code[i - 1] == ")" else "[", 0
            while i > 0:
                i -= 1
                depth += (code[i] == close) - (code[i] == opener)
                if depth == 0:
                    break
        elif code[i - 1].isalnum() or code[i - 1] == "_":
            while i > 0 and (code[i - 1].isalnum() or code[i - 1] == "_"):
                i -= 1
        else:
            break
        if code[i - 2:i] == "->":
            i -= 2
        elif i == 0 or not (code[i - 1].isalnum() or code[i - 1] == "_"):
            break
    return i


def prototype_table_calls(body):
    """An unprototyped call adds crclr, so type table calls; their only real argument is the first."""
    pattern = re.compile(r"\(void \(\*\*\)\(\)\)")
    while True:
        m = pattern.search(body)
        if not m:
            return body
        close = body.find("](", m.end())
        close2 = body.find("))(", m.end())
        if close2 != -1 and (close == -1 or close2 < close):
            start = close2 + 3
        elif close != -1:
            start = close + 2
        else:
            return body
        depth, k = 1, start
        while depth and k < len(body):
            depth += (body[k] == "(") - (body[k] == ")")
            k += 1
        args = split_args(body[start:k - 1])
        # A leftover table address in r3 isn't an argument: the entity passes straight through.
        first = args[0] if args and not args[0].startswith("lbl_") else "arg0"
        body = body[:m.start()] + "(void (**)(void *))" + body[m.end():start] + first + body[k - 1:]


def stack_locals(body, asm):
    """Give m2c's stack variables real storage, sized by the gap to the next one."""
    names = sorted(set(re.findall(r"\bsp([0-9A-F]+)\b", body)), key=lambda x: int(x, 16))
    offsets = [int(x, 16) for x in names]
    frame = re.search(r"stwu r1, -(0x[0-9a-f]+)\(r1\)", asm)
    top = int(frame.group(1), 16) if frame else (offsets[-1] + 4 if offsets else 0)
    for i, name in enumerate(names):
        offset = offsets[i]
        end = offsets[i + 1] if i + 1 < len(offsets) else top
        words = max((end - offset) // 4, 1)
        if not re.search(rf"\bsp{name}\.unk|&sp{name}\b", body):
            found = re.search(rf"(\w+) \w+, 0x{offset:x}\(r1\)", asm)
            width = WIDTH.get(found.group(1), "s32") if found else "s32"
            body = re.sub(rf"^(\s+)\? sp{name};$", rf"\1{width} sp{name};", body, flags=re.M)
        elif re.search(rf"\bsp{name}\.unk", body) or re.search(rf"^\s+\? sp{name};$", body, re.M):
            body = re.sub(rf"^(\s+)\S.*\bsp{name};$", rf"\1s32 sp{name}[{words}];", body, flags=re.M)
            def field(m):
                at = int(m.group(1), 16)
                found = re.search(rf"(\w+) \w+, 0x{offset + at:x}\(r1\)", asm)
                width = WIDTH.get(found.group(1), "s32") if found else "s32"
                return f"(*({width} *)((u8 *)sp{name} + 0x{at:X}))"
            body = re.sub(rf"\bsp{name}\.unk([0-9A-F]+)\b", field, body)
            body = re.sub(rf"&sp{name}\b", f"sp{name}", body)
    return body


def globals_and_indexes(body, asm):
    """Fix what m2c leaves for the player global, unknown types, and indexed memory accesses."""
    body = re.sub(r"^extern \S+ \*?(lbl_802C6280|lbl_803381B4|lbl_803381B0)(\[\])?;\n", "", body, flags=re.M)
    body = re.sub(r"(?<![&\w])lbl_802C6280\b(?![.\[\w])", "((u8 *)&lbl_802C6280)", body)
    body = body.replace("(? *)", "(void *)")
    body = re.sub(r"\? \*(\w)", r"void *\1", body)
    # Computed calls through a function table
    body = re.sub(r"\*\((lbl_[0-9A-F]+) \+ (\w+)\)\(", r"(*(void (**)())(\1 + \2))(", body)
    # `*(base + ...)` on an untyped base: take widths from the original's indexed accesses, in order.
    widths = [INDEXED[m] for m in re.findall(r"^(\w+x) ", "\n".join(instructions(asm)), re.M) if m in INDEXED]
    out, i, used = "", 0, 0
    body = re.sub(r"\*\(\*\(s32 \*\)", "*(s32 *)(*(s32 *)", body)
    pattern = re.compile(r"\*\((&lbl_803381B0->\w+|arg\d+|temp_r\w+|var_r\w+|lbl_803381B0|lbl_[0-9A-F]+) \+ ")
    while True:
        m = pattern.search(body, i)
        if not m:
            return out + body[i:]
        depth, k = 1, m.end()
        while depth and k < len(body):
            depth += (body[k] == "(") - (body[k] == ")")
            k += 1
        if k < len(body) and body[k] == "(":
            out += body[i:m.end()]
            i = m.end()
            continue
        width = widths[min(used, len(widths) - 1)] if widths else "s32"
        used += 1
        inner = globals_inner(body[m.end():k - 1], pattern, widths, used)
        out += body[i:m.start()] + f"*({width} *)((u8 *){m.group(1)} + {inner})"
        i = k


def globals_inner(text, pattern, widths, used):
    return text


def readable_compares(asm):
    """m2c can't read `cror` after a float compare (<= and >=), so spell those as plain branches."""
    lines = asm.splitlines()
    for i, line in enumerate(lines[:-1]):
        m = re.search(r"cror (?:un|so), eq, (lt|gt)\s*$", line)
        n = re.search(r"\b(bun|bso|bnu|bns)(lr)?\b", lines[i + 1])
        if not (m and n):
            continue
        taken = n.group(1) in ("bun", "bso")
        new = {("lt", True): "ble", ("lt", False): "bgt", ("gt", True): "bge", ("gt", False): "blt"}[m.group(1), taken]
        lines[i + 1] = lines[i + 1].replace(n.group(1), new, 1)
        lines[i] = ""
    return "\n".join(lines) + "\n"


def m2c_output(asm, context):
    """m2c's draft, cached on disk: it takes about a second per run."""
    key = hashlib.sha1((asm + Path(context).read_text()).encode()).hexdigest()
    cached = AUTO / "m2c_cache" / key
    if cached.exists():
        return cached.read_text()
    with tempfile.TemporaryDirectory() as td:
        path = Path(td) / "f.s"
        path.write_text(asm)
        r = subprocess.run([sys.executable, decomp.M2C, "-t", "ppc-gcc-c", "--context", context, path],
                           capture_output=True, text=True)
    code = r.stdout if r.returncode == 0 else ""
    cached.parent.mkdir(parents=True, exist_ok=True)
    cached.write_text(code)
    return code


def from_m2c(fn, asm, context, trim=True, extra=0):
    code = m2c_output(readable_compares(asm), context)
    if not code.strip() or "M2C_" in code:
        return None
    high = set(re.findall(r"(lbl_[0-9A-F]+)@ha", asm))
    out = []
    for line in code.splitlines():
        line = line.split("/*")[0].rstrip()
        if line.startswith("extern "):
            m = re.fullmatch(r"extern (.+?)\s*\*?\s*(lbl_[0-9A-F]+);", line)
            if not m:
                return None
            kind = "u8" if m.group(1).strip() == "?" else m.group(1).strip()
            star = " *" if line.rstrip(";").split(m.group(2))[0].rstrip().endswith("*") else " "
            out.append(f"extern {kind}{star}{m.group(2)}{'[]' if m.group(2) in high else ''};")
        elif re.match(r"^[\w? *]*\bfn_[0-9A-F]+\(.*\);$", line) or re.match(r"^[\w? *]*\b[A-Za-z_]\w*\(.*\);$", line):
            if line[0].isspace():
                out.append(line)
                continue
            line = re.sub(r"^\?\s", "void ", line)
            line = line.replace("? *", "void *").replace("?", "s32")
            out.append(line)
        else:
            out.append(line)
    body = "\n".join(out)
    if "?" in re.sub(r"\?\s*[^:;]*:", "", body) and re.search(r"(^|\s)\?\s+\w+;", body, re.M):
        return None
    widths = {}
    for ins in instructions(asm):
        m = re.fullmatch(r"(\w+) \w+, (-?0x[0-9a-f]+|0)\(r\d+\)", ins)
        if m and m.group(1) in WIDTH:
            widths.setdefault(int(m.group(2), 16), WIDTH[m.group(1)])
        m = re.fullmatch(r"(\w+) \w+, (lbl_[0-9A-F]+)@l\(r\d+\)", ins)
        if m and m.group(1) in WIDTH:
            widths.setdefault(m.group(2), WIDTH[m.group(1)])

    def global_field(m):
        offset = int(m.group(2), 16)
        low = ((offset + 0x8000) & 0xFFFF) - 0x8000
        width = widths.get(offset, widths.get(low))
        return f"(*({width} *)({m.group(1)} + 0x{offset:X}))" if width and m.group(1) in high else m.group(0)

    body = re.sub(r"\b(lbl_[0-9A-F]+)\.unk([0-9A-F]+)\b", global_field, body)
    for name in high:
        decl = re.compile(rf"(extern [^\n]*\b{name}\[\];)")
        parts = decl.split(body)
        for i in range(0, len(parts), 2):
            if re.search(rf"\b{name}@l\(r\d+\)", asm):
                parts[i] = re.sub(rf"(?<![\w&]){name}\b(?!\s*\[|\)\s*\[)", f"{name}[0]", parts[i])
            parts[i] = re.sub(rf"&{name}\b", name, parts[i])
        body = "".join(parts)
    # m2c drops an argument the function only passes along in r3 to its first call.
    calls = re.search(r"^(.*?)\nbl (\w+)$", "\n".join(instructions(asm)), re.S | re.M)
    if calls and not re.search(r"^[\w.]+ r3,", calls.group(1), re.M) and re.search(r"^\w+ r[4-9],", calls.group(1), re.M):
        callee = calls.group(2)
        m = re.search(rf"^(\s+.*?(?<!\w){callee}\()(?!arg0\b)", body, re.M)
        if m and re.search(rf"\b{fn}\((void|void \*arg0\b|s32 arg0\b|[\w *]+ arg0\b)", body):
            body = re.sub(rf"(?<!\w){callee}\(", f"{callee}(arg0, ", body[m.start():], count=1).join([body[:m.start()], ""])
            body = body.replace("(arg0, )", "(arg0)")
            body = re.sub(rf"^(\S.*\b{callee})\((?:void\)|(?=.))", r"\1(void *, ", body, flags=re.M)
            body = body.replace("(void *, ;", "(void *);").replace(", );", ");")
            body = body.replace(f"{fn}(void)", f"{fn}(void *arg0)")
    # Calls through a table of function pointers
    body = re.sub(r"\*\((lbl_[0-9A-F]+)(?:\[0\])? \+ \((.+?) \* 4\)\)\(", r"((void (**)())\1)[\2](", body)
    while True:
        m = re.search(r"->unk([0-9A-F]+)\b", body)
        if not m:
            break
        offset = int(m.group(1), 16)
        low = ((offset + 0x8000) & 0xFFFF) - 0x8000  # the low half when addis built the high half
        width = widths.get(offset, widths.get(low))
        if width is None:
            return None
        start = primary_start(body, m.start())
        expr = body[start:m.start()]
        body = f"{body[:start]}(*({width} *)((u8 *){expr} + 0x{offset:X})){body[m.end():]}"
    # A 12-byte struct copy, which m2c expands into words
    body = re.sub(
        r"^( *)(temp_\w+) = (\w+) \+ (0x\w+|\d+);\n\s*(temp_\w+) = (\w+) \+ (0x\w+|\d+);\n"
        r"\s*\(\*\(s32 \*\)\(\(u8 \*\)\6 \+ \7\)\) = \(s32\) \(\*\(s32 \*\)\(\(u8 \*\)\3 \+ \4\)\);\n"
        r"\s*\(\*\(s32 \*\)\(\(u8 \*\)\5 \+ 0x8\)\) = \(s32\) \(\*\(s32 \*\)\(\(u8 \*\)\2 \+ 0x8\)\);\n"
        r"\s*\(\*\(s32 \*\)\(\(u8 \*\)\5 \+ 0x4\)\) = \(s32\) \(\*\(s32 \*\)\(\(u8 \*\)\2 \+ 0x4\)\);$",
        r"\1*(GameVec3 *)((u8 *)\6 + \7) = *(GameVec3 *)((u8 *)\3 + \4);", body, flags=re.M)
    body = stack_locals(body, asm)
    if re.search(r"saved_reg|\bunksp|\.unk", body):
        return None
    body = prototype_table_calls(globals_and_indexes(body, asm))
    body = re.sub(r"^(\s+)\? \*", r"\1void *", body, flags=re.M)
    if trim:
        body = fix_calls(body, fn, extra)
    else:
        body = re.sub(r"^(\S.*?)\((.*)\);$", lambda m: m.group(0).replace("void *", "s32").replace("f32 *", "s32"), body, flags=re.M)
    # Variadic callees: the original sets up cr1 for them, which only an unprototyped call does.
    for callee in re.findall(r"crclr cr1eq\s*\n[^\n]*?bl (\w+)", asm):
        body = re.sub(rf"^(\S.*\b{callee})\(.*\);$", r"\1();", body, flags=re.M)
    # m2c names parameters after their registers and leaves out unused ones, which shifts the rest.
    sig = re.search(rf"\b{fn}\((.*?)\) \{{", body)
    if sig and sig.group(1) != "void":
        params = [x.strip() for x in sig.group(1).split(",")]
        named = {int(m.group(1)): x for x in params if (m := re.search(r"\barg(\d+)$", x))}
        if named:
            ints = [named.get(i, f"s32 arg{i}") for i in range(max(named) + 1)]
            floats = [x for x in params if re.search(r"\bfarg\d+$", x)]
            body = body.replace(sig.group(0), f"{fn}({', '.join(ints + floats)}) {{")
    # The compile sees Game *, so arithmetic on it would scale; m2c's offsets are in bytes.
    body = re.sub(r"(?<![\w(*)])lbl_803381B0 \+ ", "(u8 *)lbl_803381B0 + ", body)
    body = body.replace("(u8 *)(lbl_803381B0 + ", "((u8 *)lbl_803381B0 + ")
    body = re.sub(r"\(lbl_803381B0 \+ \(", "((u8 *)lbl_803381B0 + (", body)
    return f'#include "game.h"\n\n{body.strip()}\n'


def base_candidates(fn, asm, context):
    """The variants of m2c's output worth trying first, most likely first."""
    src = template(fn, instructions(asm)) or from_m2c(fn, asm, context)
    if src is not None and re.search(r"->(pad\w*|resetArea)\b", src):
        # Padding names change as fields get named, so use raw offsets here instead.
        src = from_m2c(fn, asm, context.replace("context.c", "context_min.c"))
    if src is None:
        return []
    # m2c's guessed prototypes are often wrong, so also try leaving the parameters unspecified.
    loose = re.sub(rf"^((?:extern )?[\w *]*?\b(?!{fn}\b)\w+)\(.*\);$", r"\1();", src, flags=re.M)
    candidates = [src, loose]
    candidates += [early_returns(t) for t in candidates]
    candidates += [bind_registers(t) for t in candidates]
    candidates += [next_in_r0(t) for t in candidates if "register " in t]
    untrimmed = from_m2c(fn, asm, context, trim=False)
    if untrimmed:
        candidates += [untrimmed, literal_floats(untrimmed)]
    candidates += [pass_first(t, fn, asm) for t in candidates[:4]]
    candidates += [base_local(t, fn) for t in candidates[:4]]
    extra = from_m2c(fn, asm, context, extra=1)
    if extra:
        candidates += [extra, literal_floats(extra)]
    candidates += [array_index(t) for t in candidates[:4]]
    candidates += [value_passed(t) for t in candidates[:4]]
    candidates += [index_first(t) for t in candidates[:6]]
    candidates += [flip_tail(t) for t in candidates]
    candidates += [local_global(t, fn, "lbl_803381B0", "Game *", "game") for t in candidates[:4]]
    candidates += [local_global(t, fn, "lbl_802C6280", "GameEntity *", "player") for t in candidates[:4] if "lbl_802C6280" in t]
    candidates += [inline_switch(t) for t in candidates]
    candidates += [table_local(t) for t in candidates if "(void (**)(void *))" in t]
    candidates += [plain_compares(t) for t in candidates if "cror" in asm]
    candidates += [widen_u16(t) for t in candidates]
    candidates += [pointer_steps(t) for t in candidates]
    candidates += [pass_args(t, fn) for t in candidates]
    candidates += [literal_floats(t) for t in candidates if "extern f32" in t]
    return list(dict.fromkeys(candidates))


def attempt(job):
    fn, asm, context = job
    candidates = base_candidates(fn, asm, context)
    if not candidates:
        return fn, None
    want = [x[0] for x in decomp.original(fn, asm)]
    best, best_score = None, -1
    for text in candidates:
        score = similarity(fn, text, want)
        if score == len(want):
            return fn, text
        if score > best_score:
            best, best_score = text, score
    # Reordered code scores low by position even when it's nearly right, so short functions always get repairs.
    if best is None or len(want) > 80 or (len(want) > 40 and best_score < len(want) * 0.3):
        return fn, None
    for name, layouts in LAYOUTS.items():
        if not re.search(rf"\b{name}\(", best.split(f"{fn}(", 1)[-1]):
            continue
        for base in list(dict.fromkeys(candidates))[:12]:
            for layout in layouts:
                text = apply_layout(base, fn, name, layout)
                score = similarity(fn, text, want)
                if score == len(want):
                    return fn, text
                if score > best_score:
                    best, best_score = text, score
    for repair in (fix_returns, fix_widths, permute_block):
        repaired = repair(fn, best, want, best_score)
        if repaired[1] == len(want):
            return fn, repaired[0]
        best, best_score = repaired
    # The compiler often emits independent statements in a different order, so try swapping
    # nearby statements, keeping any swap that improves the match.
    tries = 0
    improved = True
    while improved and tries < 200:
        improved = False
        lines = best.split("\n")
        for i in range(len(lines) - 1):
            for k in range(i + 1, min(i + 5, len(lines))):
                a, b = lines[i], lines[k]
                if not (a.endswith(";") and b.endswith(";") and a.startswith(" ") and b.startswith(" ")):
                    break
                indent = len(a) - len(a.lstrip())
                if len(b) - len(b.lstrip()) != indent or re.match(r"\s*(return|[\w *]+ \w+;$)", a):
                    break
                lines[i], lines[k] = b, a
                text = "\n".join(lines)
                tries += 1
                score = similarity(fn, text, want)
                if score == len(want):
                    return fn, text
                if score > best_score:
                    best, best_score, improved = text, score, True
                    break
                lines[i], lines[k] = a, b
            if improved:
                break
    return fn, None


# Spawn functions whose argument setup order only comes out right with floats among the integers,
# found by hand. i = int, f = float, u = u8.
LAYOUTS = {
    "fn_800F47C8": ["fiiiiifffiu"],
    "fn_8009F3C4": ["iiiiiiffffuu", "iiiiiffffiuu", "iiiifififufu", "fiiiiifffiuu", "fffiiiiifiuu"],
}


def apply_layout(text, fn, name, layout):
    """Rewrite a function's prototype and calls so its arguments follow layout."""
    head, sep, body = text.partition(f"{fn}(")
    if not re.search(rf"^\S.*\b{name}\(", head, re.M):
        return text
    kinds = {"i": "s32", "f": "f32", "u": "u8"}
    head = re.sub(rf"^(\S.*\b{name})\(.*\);$", lambda m: f"{m.group(1)}({', '.join(kinds[c] for c in layout)});", head, flags=re.M)
    out, rest = "", body
    while True:
        m = re.search(rf"(?<!\w){name}\(", rest)
        if not m:
            break
        start, depth, i = m.end(), 1, m.end()
        while depth and i < len(rest):
            depth += (rest[i] == "(") - (rest[i] == ")")
            i += 1
        args = split_args(rest[start:i - 1])
        count = layout.count("f")
        ints, floats = args[:len(args) - count], args[len(args) - count:]
        if len(ints) != len(layout) - count:
            return text
        ints, floats = iter(ints), iter(floats)
        out += rest[:start] + ", ".join(next(floats) if c == "f" else next(ints) for c in layout) + ")"
        rest = rest[i:]
    return head + sep + out + rest


def pass_first(text, fn, asm):
    """A first call that never sets r3 passes the caller's own first argument along."""
    first = re.search(r"^(.*?)\nbl (\w+)$", "\n".join(instructions(asm)), re.S | re.M)
    if not first or re.search(r"^[\w.]+ r3,", first.group(1), re.M):
        return text
    head, sep, body = text.partition(f"{fn}(")
    new = re.sub(rf"(?<!\w){first.group(2)}\(0\b", f"{first.group(2)}(arg0", body, count=1)
    if new == body:
        return text
    return head + sep + new.replace("void) {", "void *arg0) {", 1)


def base_local(text, fn):
    """A struct global reached with lis/addi and then offsets is read through a local pointer."""
    head, sep, body = text.partition(f"{fn}(")
    names = [n for n in re.findall(r"^extern u8 (lbl_[0-9A-F]+)\[\];$", head, re.M) if f"{n} + 0x" in body]
    if not names:
        return text
    name = names[0]
    open_brace = body.index("{\n") + 2
    inner = re.sub(rf"\b{name}\b", "base", body[open_brace:])
    return f"{head}{sep}{body[:open_brace]}    u8 *base = {name};\n{inner}"


def array_index(text):
    """Write `*(T *)(base + i * sizeof T)` as `((T *)base)[i]`; the operand order differs in the code."""
    sizes = {"u8": 1, "s16": 2, "u16": 2, "s32": 4, "f32": 4}
    def index(m):
        kind, base, value, scale = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        return f"(({kind} *){base})[{value}]" if sizes.get(kind) == scale else m.group(0)
    return re.sub(r"\*\((\w+) \*\)\(\(u8 \*\)(lbl_[0-9A-F]+) \+ \((\w+) \* (\w+)\)\)", index, text)


def value_passed(text):
    """`if (x != 0) { ...; f(arg0); }` is usually `f(x)`: m2c misses that r3 still holds x."""
    def fix(m):
        indent, value, block = m.group(1), m.group(2), m.group(3)
        new = re.sub(r"(\bfn_[0-9A-F]+)\(arg0\b", rf"\1(temp_value", block, count=1)
        if new == block:
            return m.group(0)
        return f"{indent}{{ s32 temp_value = {value}; if (temp_value != 0) {{\n{new}\n{indent}}} }}"
    return re.sub(r"^( +)if \(\(s32\) (.+?) != 0\) \{\n(.*?)\n\1\}$", fix, text, count=1, flags=re.M | re.S)


def permute_block(fn, text, want, score):
    """Try every order of short runs of store statements. The compiler reorders them unpredictably."""
    import itertools
    lines = text.split("\n")
    tries, i = 0, 0
    while i < len(lines):
        j = i
        indent = len(lines[i]) - len(lines[i].lstrip())
        while (j < len(lines) and lines[j].endswith(";") and lines[j].startswith(" ") and "fn_" not in lines[j]
               and "return" not in lines[j] and " = " in lines[j] and len(lines[j]) - len(lines[j].lstrip()) == indent):
            j += 1
        if 2 <= j - i <= 6:
            base = lines[i:j]
            for order in itertools.permutations(base):
                if tries >= 200:
                    return "\n".join(lines), score
                if list(order) == base:
                    continue
                candidate = lines[:i] + list(order) + lines[j:]
                tries += 1
                new = similarity(fn, "\n".join(candidate), want)
                if new > score:
                    lines, score = candidate, new
                    if score == len(want):
                        return "\n".join(lines), score
                    base = list(order)
        i = max(j, i + 1)
    return "\n".join(lines), score


def index_first(text):
    """The index register comes first in indexed loads when the source adds it to the table."""
    text = re.sub(r"\((lbl_[0-9A-F]+) \+ (temp_r\w+|var_r\w+)\)", r"(\2 + \1)", text)
    return re.sub(r"\(\(u8 \*\)(lbl_[0-9A-F]+) \+ (\(.*?\* \w+\))\)", r"(\2 + (u8 *)\1)", text)


def flip_tail(text):
    """`if (!x) return A; return B;` often comes from `if (x) return B; return A;`."""
    return re.sub(r"^    if \(!(\(.*\))\) \{\n        return ([^;]+);\n    \}\n    return ([^;]+);$",
                  r"    if \1 {\n        return \3;\n    }\n    return \2;", text, flags=re.M)


def local_global(text, fn, name, kind, local):
    """Read a global once into a local pointer, where the original keeps it in a register."""
    head, sep, body = text.partition(f"{fn}(")
    if name not in body:
        return text
    open_brace = body.index("{\n") + 2
    inner = body[open_brace:]
    if name == "lbl_802C6280":
        inner = inner.replace("((u8 *)&lbl_802C6280)", f"((u8 *){local})").replace("lbl_802C6280.", f"{local}->")
        init = "&lbl_802C6280"
    else:
        inner = re.sub(rf"\b{name}\b", local, inner)
        init = name
    return f"{head}{sep}{body[:open_brace]}    {kind}{local} = {init};\n{inner}"


def table_local(text):
    """Loading the handler into a local first sets the call's argument up after the table read."""
    return re.sub(r"^(\s+)(\(*(?:\*)?\(void \(\*\*\)\(void \*\)\).*?[\])]\)?)\((\w+)\);$",
                  r"\1{ void (*handler)(void *) = \2; handler(\3); }", text, flags=re.M)


def inline_switch(text):
    """m2c copies a switch's value to a local when the original reads the field in the switch."""
    for m in re.finditer(r"^\s+(temp_r\d+(?:_\d+)?) = ([^;]+);\n", text, re.M):
        name, value = m.group(1), m.group(2)
        if len(re.findall(rf"\b{name}\b", text)) == 3 and re.search(rf"switch \(\(s32\) {name}\)", text):
            text = text[:m.start()] + text[m.end():]
            text = re.sub(rf"switch \(\(s32\) {name}\)", f"switch ({value})", text)
            return re.sub(rf"^\s+[\w *]*\b{name};\n", "", text, flags=re.M)
    return text


def plain_compares(text):
    """Spell `!(a < b)` as `a >= b`, which is what compiles to cror after a float compare."""
    out, i = "", 0
    while True:
        j = text.find("!(", i)
        if j < 0:
            return out + text[i:]
        depth, k, top = 1, j + 2, None
        while depth and k < len(text):
            ch = text[k]
            depth += (ch == "(") - (ch == ")")
            if depth == 1 and text[k:k + 3] in (" < ", " > "):
                top = k
            k += 1
        if top is None or "&&" in text[j:k] or "||" in text[j:k]:
            out += text[i:j + 2]
            i = j + 2
            continue
        new = ">=" if text[top + 1] == "<" else "<="
        out += text[i:j] + "(" + text[j + 2:top] + f" {new} " + text[top + 3:k]
        i = k


def pointer_steps(text):
    """m2c writes pointer steps in bytes; C scales them by the element size."""
    sizes = {"void *": 4, "s32 ": 4, "u32 ": 4, "f32 ": 4, "s16 ": 2, "u16 ": 2}
    for kind, name in re.findall(r"^\s+(void \*|s32 |u32 |f32 |s16 |u16 )\*(\w+);$", text, re.M):
        size = sizes[kind]
        text = re.sub(rf"^(\s+{name} \+= )(\d+);$",
                      lambda m: f"{m.group(1)}{int(m.group(2)) // size};" if int(m.group(2)) % size == 0 else m.group(0),
                      text, flags=re.M)
    return text


def fix_returns(fn, text, want, score):
    """A callee that returns a value the caller ignores sets up its arguments in another order."""
    tries = 0
    for name in re.findall(r"^void (\w+)\(.*\);$", text, re.M):
        if tries >= 12:
            break
        new = re.sub(rf"^void {name}\(", f"s32 {name}(", text, flags=re.M)
        tries += 1
        new_score = similarity(fn, new, want)
        if new_score > score:
            text, score = new, new_score
    return text, score


def fix_widths(fn, text, want, score):
    """A field offset used at two widths gets the first one everywhere, so flip single uses."""
    names = {"u8": "stb lbz", "u16": "sth lhz", "s16": "sth lha", "s32": "stw lwz", "f32": "stfs lfs"}
    offsets = {}
    for ins in want:
        m = re.match(r"(\w+) [rf]\d+,(-?\d+)\(", ins)
        if m:
            offsets.setdefault(int(m.group(2)), set()).update(k for k, v in names.items() if m.group(1) in v.split())
    tries = 0
    for offset, widths in offsets.items():
        if len(widths) < 2:
            continue
        for use in re.finditer(rf"\*\((\w+) \*\)\(\(u8 \*\)[^;]*? \+ 0x{offset:X}\)", text):
            for width in widths - {use.group(1)}:
                if tries >= 40:
                    return text, score
                new = text[:use.start(1)] + width + text[use.end(1):]
                tries += 1
                new_score = similarity(fn, new, want)
                if new_score > score:
                    return fix_widths(fn, new, want, new_score)
    return text, score


def early_returns(text):
    """Turn m2c's `var_r3 = K; ... return var_r3;` into direct returns."""
    m = re.search(r"^    return (var_r3);$", text, re.M)
    if not m or not re.search(r"^\s+var_r3 = [^;]+;$", text, re.M):
        return text
    first = re.search(r"^    var_r3 = ([^;]+);\n", text, re.M)
    if not first:
        return text
    text = text[:first.start()] + text[first.end():]
    text = re.sub(r"^(\s+)var_r3 = ([^;]+);$", r"\1return \2;", text, flags=re.M)
    text = text.replace("    return var_r3;", f"    return {first.group(1)};")
    return re.sub(r"^    \S+ \*?var_r3;\n", "", text, flags=re.M)


def widen_u16(text):
    """m2c types values by how they are stored; a u16 local adds masks the original doesn't have."""
    return re.sub(r"^(\s+)[us]16 ((?:var|temp)_r\d+);$", r"\1s32 \2;", text, flags=re.M)


def pass_args(text, fn):
    """m2c passes a temp that happens to be in an argument register; really it is the argument."""
    head, sep, body = text.partition(f"{fn}(")
    def replace(m):
        args = split_args(m.group(2))
        for i, arg in enumerate(args):
            if re.fullmatch(r"temp_r\d+", arg) and re.search(rf"\barg{i}\b", body):
                args[i] = f"arg{i}"
        return f"{m.group(1)}({', '.join(args)});"
    return head + sep + re.sub(r"^(\s+fn_[0-9A-F]+)\((.*)\);$", replace, body, flags=re.M)


FLOATS = {}


def load_floats():
    for path in glob.glob(str(game.BUILT / "asm/**/*rodata*.s"), recursive=True):
        for m in re.finditer(r"^\.obj (lbl_[0-9A-F]+), \w+\n\s*\.float (\S+)$", Path(path).read_text(), re.M):
            FLOATS[m.group(1)] = m.group(2)


def literal_floats(text):
    """Use float constants directly; the compiler copies a repeated literal differently from a load."""
    def value(m):
        if m.group(1) not in FLOATS:
            return m.group(0)
        v = FLOATS[m.group(1)]
        return f"{v}f" if "." in v or "e" in v else f"{v}.0f"
    text = re.sub(r"(lbl_[0-9A-F]+)\[0\]", value, text)
    # Keep a declaration if the name is still used as an address.
    return re.sub(r"^extern f32 (lbl_[0-9A-F]+)\[\];\n",
                  lambda m: "" if m.group(1) in FLOATS and text.count(m.group(1)) == 1 else m.group(0), text, flags=re.M)


def next_in_r0(text):
    """`x = temp + 1` with temp bound reuses temp's register; the original computes it in r0."""
    return re.sub(r"^(\s+)(\(\*\(u8 \*\).*\)\)) = \(u8\) \((temp_r\d+) \+ 1\);$",
                  r'\1{ register u8 next asm("r0"); next = \3 + 1; \2 = next; }', text, flags=re.M)


def bind_registers(text):
    """Bind m2c's locals to the registers they are named after. A matching aid, not original source."""
    def bind(m):
        reg = f'r{m.group(4)}' if m.group(3) == "r" else f'fr{m.group(4)}'
        return f'{m.group(1)}register {m.group(2)} asm("{reg}");'
    return re.sub(r"^(\s+)([\w *]+?\b(?:var|temp)_([rf])(\d+));$", bind, text, flags=re.M)


def similarity(fn, text, want):
    """Instructions matching in position, or -1 if the source doesn't compile. A full score also
    needs the strict check: right targets and constants, and data that can be placed."""
    try:
        with tempfile.TemporaryDirectory() as td:
            path = Path(td) / f"{fn}.c"
            path.write_text(text)
            got = [x[0] for x in decomp.compiled(fn, path)]
            if len(got) == len(want):
                # Real words decide: the text comparison can't see targets, and a bug in it can hide a match.
                result = strict_check.verify_source(fn, path)
                if result and result.ok:
                    return len(want)
                if got == want:
                    return len(want) - 1
    except (SystemExit, Exception):
        return -1
    if len(got) != len(want):
        return sum(a == b for a, b in zip(got, want)) // 2
    return sum(a == b for a, b in zip(got, want))


def prepare_context():
    """Write the m2c context files; returns the path of the full one."""
    decomp.require_m2c()
    context = AUTO / "context.c"
    headers = "".join(f'#include "{h}"\n' for h in decomp.CONTEXT_HEADERS)
    r = subprocess.run(["cpp", "-P", "-I", str(ROOT / "include"), "-"], input=headers, capture_output=True, text=True)
    context.write_text(r.stdout)
    types = subprocess.run(["cpp", "-P", "-I", str(ROOT / "include"), "-"], input='#include "types.h"\n',
                           capture_output=True, text=True).stdout
    (AUTO / "context_min.c").write_text(types + "extern void* lbl_803381B0;\n")
    return context


def gen(max_bytes, lo, hi):
    AUTO.mkdir(parents=True, exist_ok=True)
    rejected = set(REJECTED.read_text().split()) if REJECTED.exists() else set()
    context = prepare_context()
    jobs = []
    ALL_ASM.update(unlinked_asm())
    load_signatures()
    load_floats()
    for fn, asm in sorted(ALL_ASM.items()):
        addr = int(fn[3:], 16)
        if lo <= addr < hi and fn not in SKIP and fn not in rejected and not (AUTO / f"{fn}.c").exists():
            if len(instructions(asm)) * 4 <= max_bytes:
                jobs.append((fn, asm, str(context)))
    done = 0
    with ProcessPoolExecutor(max_workers=4) as pool:
        for fn, src in pool.map(attempt, jobs, chunksize=4):
            if src:
                (AUTO / f"{fn}.c").write_text(src)
                done += 1
    print(f"tried {len(jobs)}, matched {done}, waiting to land {len(list(AUTO.glob('fn_*.c')))}")


NUMBER = re.compile(r"(?<![\w.])-?\d+\b")


def shape(pairs):
    """Instruction pattern and the numbers that fill it, from decomp's normalized instructions."""
    norm = [x[0] for x in pairs]
    return tuple(NUMBER.sub("N", x) for x in norm), [int(n) for x in norm for n in NUMBER.findall(x)]


def exemplar_info(path):
    """(fn, pattern, numbers, symbols) of a single-function source, or None."""
    text = path.read_text()
    names = re.findall(r"^[\w *]*?\b(fn_[0-9A-F]+)\([^)]*\)\s*\{", text, re.M)
    if len(names) != 1:
        return None
    fn = names[0]
    try:
        pairs = decomp.compiled(fn, path)
        with tempfile.TemporaryDirectory() as td:
            obj = Path(td) / "o.o"
            decomp.compile_source(path, obj, fn)
            dump = subprocess.run([decomp.OBJDUMP, "-dr", "-M", "gekko", obj], capture_output=True, text=True).stdout
    except (SystemExit, Exception):
        return None
    symbols = [x for x in re.findall(r"R_PPC_\w+\s+(\S+)", dump) if not x.startswith(".text")]
    if any(x.startswith(".") for x in symbols):
        return None
    pattern, numbers = shape(pairs)
    return str(path), fn, pattern, numbers, symbols


def sibling_source(ex, fn, asm):
    """The exemplar's source rewritten for fn, or None if its symbols or numbers don't line up."""
    path, ex_fn, pattern, numbers, symbols = ex
    their_pattern, their_numbers = shape(decomp.original(fn, asm))
    if their_pattern != pattern or len(their_numbers) != len(numbers):
        return None
    ins = instructions(asm)
    their_symbols = []
    for i in ins:
        their_symbols += re.findall(r"\b((?:fn|lbl)_[0-9A-F]+|[A-Za-z_]\w*)@(?:ha|l|sda21)", i)
        m = re.match(r"(?:bl|b) ([A-Za-z_]\w*)$", i)
        if m:
            their_symbols.append(m.group(1))
    if len(their_symbols) != len(symbols):
        return None
    mapping = {ex_fn: fn}
    for a, b in zip(symbols, their_symbols):
        if mapping.setdefault(a, b) != b:
            return None
    text = Path(path).read_text()
    swaps = {}
    for a, b in zip(numbers, their_numbers):
        if a != b:
            if swaps.setdefault(a, b) != b:
                return None
    # Simultaneous so a rewritten value can't be rewritten again.
    table = {}
    for a, b in swaps.items():
        table[f"0x{a & 0xFFFFFFFF:X}"] = f"0x{b & 0xFFFFFFFF:X}"
        table[f"0x{(a & 0xFFFF) << 16:X}"] = f"0x{(b & 0xFFFF) << 16:X}"
    for a, b in mapping.items():
        table[a] = b
    if not table:
        return text
    pat = re.compile("|".join(rf"\b{re.escape(k)}\b" for k in sorted(table, key=len, reverse=True)))
    return pat.sub(lambda m: table[m.group(0)], text)


def try_family(job):
    fn, asm, exemplars = job
    want = [x[0] for x in decomp.original(fn, asm)]
    for ex in exemplars:
        text = sibling_source(ex, fn, asm)
        if text and similarity(fn, text, want) == len(want):
            return fn, text
    return fn, None


def family():
    """Rewrite linked functions, plus any exemplars in parked/exemplars, for same-shaped unlinked ones."""
    AUTO.mkdir(parents=True, exist_ok=True)
    rejected = set(REJECTED.read_text().split()) if REJECTED.exists() else set()
    paths = list((ROOT / "src/game").glob("fn_*.c")) + list((ROOT / "parked/exemplars").glob("fn_*.c"))
    with ProcessPoolExecutor(max_workers=4) as pool:
        infos = [x for x in pool.map(exemplar_info, paths, chunksize=16) if x]
    by_shape = {}
    for info in infos:
        by_shape.setdefault(info[2], []).append(info)
    jobs = []
    for fn, asm in sorted(unlinked_asm().items()):
        addr = int(fn[3:], 16)
        if not game.GAME_CODE[0] <= addr < game.GAME_CODE[1] or fn in SKIP or fn in rejected or (AUTO / f"{fn}.c").exists():
            continue
        found = by_shape.get(shape(decomp.original(fn, asm))[0])
        if found:
            jobs.append((fn, asm, found[:6]))
    done = 0
    with ProcessPoolExecutor(max_workers=4) as pool:
        for fn, src in pool.map(try_family, jobs, chunksize=4):
            if src:
                (AUTO / f"{fn}.c").write_text(src)
                done += 1
    print(f"{len(infos)} exemplars, {len(jobs)} functions with a same-shaped exemplar, matched {done}")


def build(fns, base_splits, base_config):
    """Link fns on top of the saved config; True only if main.dol is byte-identical."""
    head, _, rest = base_splits.partition("\n\n")
    blocks = rest.strip().split("\n\n")
    objects = ""
    symbols = game.SYMBOLS.read_text()
    for fn in fns:
        m = re.search(rf"^{fn} = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", symbols, re.M)
        start, size = int(m.group(1), 16), int(m.group(2), 16)
        block = f"game/{fn}.c:\n\t.text       start:0x{start:08X} end:0x{start + size:08X}"
        result = strict_check.verify_source(fn, (AUTO / f"{fn}.c").resolve())
        for section, (low, high) in result.placement.items():
            block += f"\n\t{section:<11} start:0x{low:08X} end:0x{high:08X}"
        blocks.append(block)
        align = f", section_align={result.section_align!r}".replace("'", '"') if result.section_align else ""
        objects += f'            Object(Matching, "game/{fn}.c"{align}),\n'
        (ROOT / f"src/game/{fn}.c").write_text((AUTO / f"{fn}.c").read_text())
    blocks.sort(key=lambda b: int(re.search(r"start:0x([0-9A-F]+)", b).group(1), 16))
    SPLITS.write_text(head + "\n\n" + "\n\n".join(blocks) + "\n")
    CONFIG.write_text(base_config.replace(game.GAME_ANCHOR, game.GAME_ANCHOR + objects, 1))
    cfg = subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True, text=True)
    if cfg.returncode:
        LOG.write_text(cfg.stdout + cfg.stderr)
        return False
    b = subprocess.run("ulimit -v 6000000; ninja -j4 2>&1", shell=True, cwd=ROOT, capture_output=True, text=True)
    LOG.write_text(b.stdout[-20000:])
    digest = subprocess.run(["sha1sum", game.BUILT / "main.dol"], cwd=ROOT, capture_output=True, text=True).stdout.split()
    return b.returncode == 0 and "main.dol: OK" in b.stdout and digest and digest[0] == game.SHA1


def extern_fallback(fn):
    """If placing a candidate's own constants failed, refer to the originals in the assembly instead."""
    path = AUTO / f"{fn}.c"
    text = path.read_text()
    if not re.search(r"\d\.\d*(?:e-?\d+)?f\b", text):
        return False
    load_floats()
    labels = dict.fromkeys(re.findall(r"(lbl_[0-9A-F]+)@", RAW_ASM[fn]))
    values = {}
    for label in labels:
        if label in FLOATS:
            value = FLOATS[label]
            values.setdefault(f"{value}f" if "." in value or "e" in value else f"{value}.0f", label)
    new = re.sub(r"-?\b\d+\.\d*(?:e-?\d+)?f\b|-\d+\.\d*f", lambda m: f"{values[m.group(0)]}[0]" if m.group(0) in values else m.group(0), text)
    if new == text or re.search(r"\d\.\d*(?:e-?\d+)?f\b", new):
        return False
    decls = "".join(f"extern f32 {label}[];\n" for label in values.values() if f"{label}[0]" in new)
    new = new.replace('#include "game.h"\n', f'#include "game.h"\n\n{decls}', 1) if '#include "game.h"' in new else decls + new
    want = [x[0] for x in decomp.original(fn, RAW_ASM[fn])]
    if similarity(fn, new, want) != len(want):
        return False
    path.write_text(new)
    return True


def reject(fn, reason):
    """Don't retry fn, and record why. A link failure after a strict pass is a gap in the checker."""
    with REJECTED.open("a") as f:
        f.write(fn + "\n")
    with (AUTO / "rejected_reasons.txt").open("a") as f:
        f.write(f"{fn}\t{reason}\n")
    (AUTO / f"{fn}.c").unlink(missing_ok=True)
    print(f"{fn}: rejected: {reason}", flush=True)


def first_difference():
    r = subprocess.run([sys.executable, "tools/dol_diff.py"], cwd=ROOT, capture_output=True, text=True)
    lines = r.stdout.splitlines()
    return lines[0] if lines else "the build itself failed; see last_build.log"


def land_batch(fns, commit):
    """Landed functions from fns. Halves on failure; the working tree ends at a good state."""
    base_splits, base_config = SPLITS.read_text(), CONFIG.read_text()

    def restore():
        SPLITS.write_text(base_splits)
        CONFIG.write_text(base_config)
        for fn in fns:
            (ROOT / f"src/game/{fn}.c").unlink(missing_ok=True)

    try:
        if build(fns, base_splits, base_config):
            return landed(fns, commit)
    except BaseException:
        restore()
        raise
    restore()
    if len(fns) == 1 and extern_fallback(fns[0]):
        return land_batch(fns, commit)
    if len(fns) == 1:
        reject(fns[0], "passed the strict check but failed the link: " + first_difference())
        return 0
    mid = len(fns) // 2
    return land_batch(fns[:mid], commit) + land_batch(fns[mid:], commit)


def landed(fns, commit):
    if commit:
        paths = [SPLITS, CONFIG, game.SYMBOLS] + [f"src/game/{f}.c" for f in fns]
        subprocess.run(["git", "add", *paths], cwd=ROOT, check=True)
        msg = f"Auto-match {len(fns)} small game functions, {fns[0]} to {fns[-1]}"
        # Name the paths: another session's staged files aren't part of this commit.
        subprocess.run(["git", "commit", "-qm", msg, "--", *paths], cwd=ROOT, check=True)
    for fn in fns:
        (AUTO / f"{fn}.c").unlink()
    print(f"{'committed' if commit else 'linked'} {len(fns)}: {fns[0]}..{fns[-1]}", flush=True)
    return len(fns)


def land(count, batch, commit):
    signal.signal(signal.SIGTERM, lambda *_: sys.exit("terminated"))
    AUTO.mkdir(parents=True, exist_ok=True)
    RAW_ASM.update(unlinked_asm())
    todo, waiting = [], []
    for fn in sorted(p.stem for p in AUTO.glob("fn_*.c")):
        if unit := strict_check.unit_at(".text", int(fn[3:], 16)):
            print(f"{fn}: left out, it has a unit already ({unit})")
        else:
            waiting.append(fn)
    for fn in waiting[:count]:
        result = strict_check.verify_source(fn, (AUTO / f"{fn}.c").resolve())
        if result is None:
            reject(fn, "doesn't compile")
        elif not result.ok:
            reject(fn, result.problems[0])
        else:
            todo.append(fn)
    total = 0
    for i in range(0, len(todo), batch):
        with decomp.build_lock():
            if commit:
                decomp.require_clean_config()
            strict_check.forget_units()
            total += land_batch(todo[i:i + batch], commit)
    # A rejected last candidate leaves its failed build behind, so always end on a verified rebuild.
    with decomp.build_lock():
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)
        b = subprocess.run("ulimit -v 6000000; ninja -j4 2>&1", shell=True, cwd=ROOT, capture_output=True, text=True)
        LOG.write_text(b.stdout[-20000:])
        digest = subprocess.run(["sha1sum", game.BUILT / "main.dol"], cwd=ROOT, capture_output=True, text=True).stdout.split()[0]
    print(f"landed {total} of {len(todo)}; main.dol {'OK' if digest == game.SHA1 else 'MISMATCH ' + digest}")


if __name__ == "__main__":
    args = [arg for arg in sys.argv[1:] if arg != "--commit"]
    if args[:1] == ["family"]:
        family()
    elif args[:1] == ["gen"] and len(args) > 1:
        lo = int(args[2], 16) if len(args) > 2 else game.GAME_CODE[0]
        hi = int(args[3], 16) if len(args) > 3 else game.GAME_CODE[1]
        gen(int(args[1]), lo, hi)
    elif args[:1] == ["land"] and len(args) > 1:
        land(int(args[1]), int(args[2]) if len(args) > 2 else 100, "--commit" in sys.argv)
    else:
        sys.exit(__doc__)
