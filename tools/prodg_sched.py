#!/usr/bin/env python3
"""Explain the ProDG (GCC 2.95) instruction scheduler's decisions for a game-code draft.

  python3 tools/prodg_sched.py FILE.c                  # where the draft's order differs from the original, and why
  python3 tools/prodg_sched.py FILE.c --why 117 98     # why insn 117 and insn 98 come out in the order they do
  python3 tools/prodg_sched.py FILE.c --list           # every instruction with its insn number, block and clocks
  python3 tools/prodg_sched.py FILE.c --block 3        # the compiler's table and every cycle of one block
  python3 tools/prodg_sched.py --selftest 300          # check the rules on 300 linked game functions
  options: --fn NAME (default: the fn_XXXXXXXX in the file name), --out DIR (default build/wip/sched/<file stem>),
           --limit N (how many out-of-order pairs to explain, default 3)

The compiler prints all of this itself. `-da -fsched-verbose-5` writes each block's dependency table (priority,
latency, forward dependences), every cycle's ready list and every pick into base.i.sched (first pass, before
register allocation) and base.i.sched2 (second pass, after it), followed by the insns with the kind of every
dependence; `-dp` writes each instruction's insn number into the assembly. This script joins them and gives the
reason for each pick from these rules (haifa-sched.c of GCC 2.95, checked against this compiler):

  Ready insns are sorted by
    1. priority: the longest latency path from the insn to the end of its block. A true dependence (the later
       insn uses what the earlier one produces) costs the producer's latency: a load or a store 2, most others
       1, and 4 into a jump or call through a register. Any other dependence costs 1, and so does one into an
       insn the machine description doesn't know (inline asm, a USE).
       First pass only: when an insn becomes ready and it creates a register that is set nowhere else and is
       still live at the end of the block, its priority is raised to that of the insn whose issue made it ready.
    2. first pass only: register weight, lower first. Weight is the SETs and CLOBBERs in the insn minus the
       registers whose last use it is.
    3. an insn that does not wait on a slow result of the insn issued last, before one that does (rare)
    4. the number of insns that depend on it, more first
    5. original position, earlier first
  The two best are issued each cycle, but only one load or store: an insn whose unit is busy is put back.

Every run checks the rules against what the compiler printed, and the first lines of the output say how many
priorities, ready times and ready-list orders they reproduce. On 1,200 linked game functions (2026-12-19) that
was every ready-list order (25,851), every ready time (72,809) and all but 6 of 104,781 priorities. Where the
rules and the compiler disagree the compiler's numbers are used and the line is marked.

What usually decides a swapped pair is a store followed by a load. The load waits two cycles for the store when
the compiler thinks they may overlap, and its rule for that (alias.c, true_dependence) depends on how the
source spells the access: a store to a struct field (`p->field`) cannot overlap a plain global or another
scalar at a fixed address, while a store through a cast pointer (`*(f32 *)((u8 *)p + N)`) may overlap anything.
fn_80152220 matched once its fields were written as fields.

Not covered: why the compiler moves an insn between blocks of a multi-block region (first pass), and which
unit is busy when. Game code only: the codec is CodeWarrior.

Set VJ_ROOT to the checkout that has build/ when this file is run from another copy of the repository.
"""
import difflib
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.environ.get("VJ_ROOT") or Path(__file__).resolve().parents[1]).resolve()
sys.path.insert(0, str(ROOT / "tools"))
import decomp
import match_search as ms

HARD = 77   # register numbers below this are machine registers
# Machine registers a call clobbers (rs6000 SysV): r0, r3-r12, f0-f13, lr, ctr, cr0, cr1, cr5-cr7.
CALL_CLOBBERED = set([0] + list(range(3, 13)) + list(range(32, 46)) + [65, 66, 68, 69, 73, 74, 75])
DEATH = ("expr_list:REG_DEAD", "expr_list:REG_UNUSED")


# ---------------------------------------------------------------- RTL

def tokens(text):
    return re.findall(r'"(?:[^"\\]|\\.)*"|\[[^\]]*\]|\{[^}]*\}|[()]|[^\s()]+', text)


def parse(tok, i=0):
    """One parenthesised RTL expression starting at tok[i] == '(' as nested lists."""
    assert tok[i] == "("
    out, i = [], i + 1
    while tok[i] != ")":
        if tok[i] == "(":
            sub, i = parse(tok, i)
            out.append(sub)
        else:
            out.append(tok[i])
            i += 1
    return out, i + 1


def function_section(path, fn):
    parts = re.split(r"^;; Function (\S+)\s*$", Path(path).read_text(errors="replace"), flags=re.M)
    for name, body in zip(parts[1::2], parts[2::2]):
        if name == fn:
            return body
    return ""


def live_at_start(path, fn):
    """{block: registers live at its start}, from the `;; Start of basic block N, registers live:` lines."""
    out = {}
    for m in re.finditer(r"^;; Start of basic block (\d+), registers live:(.*)$", function_section(path, fn), flags=re.M):
        out[int(m.group(1))] = {int(t) for t in re.sub(r"\[[^\]]*\]", " ", m.group(2)).split()}
    return out


def rtl_insns(path, fn):
    """The insns of fn in a dump: {uid: {...}}. 'block' is the basic block the dump prints the insn in. 'links'
    is the insn's LOG_LINKS as {earlier insn: kind}; in the dump written after a scheduling pass those are the
    scheduler's own dependences, with kind '' for a true dependence, 'ANTI' or 'OUTPUT'."""
    body, insns, block = function_section(path, fn), {}, None
    marks = [(m.start(), m) for m in re.finditer(r"^;; Start of basic block (\d+)|^\((insn|jump_insn|call_insn)\S* ", body, flags=re.M)]
    for k, (a, m) in enumerate(marks):
        if m.group(1) is not None:
            block = int(m.group(1))
            continue
        chunk = body[a:marks[k + 1][0] if k + 1 < len(marks) else len(body)]
        end = chunk.find("\n\n")
        try:
            sexp, _ = parse(tokens(chunk if end < 0 else chunk[:end]))
        except (IndexError, AssertionError):
            continue
        lists = [x for x in sexp[5:] if isinstance(x, list)]
        info = {"uid": int(sexp[1]), "kind": m.group(2), "pattern": sexp[4], "notes": lists[1] if len(lists) > 1 else [],
                "usage": lists[2] if len(lists) > 2 else [], "block": block, "links": {}}
        link = lists[0] if lists else None
        while head(link) == "insn_list":
            info["links"][int(link[1])] = link[0].partition(":REG_DEP_")[2]
            link = link[2] if len(link) > 2 else None
        analyze(info)
        insns[info["uid"]] = info
    return insns


def head(x):
    """The operator of an expression without its mode and flags. The dump writes a parallel as `(parallel[ ... ] )`."""
    return x[0].rstrip("[").split(":")[0].split("/")[0] if isinstance(x, list) and x and isinstance(x[0], str) else None


def reg_id(x):
    return int(x[1]) if head(x) == "reg" else None


def symbol(x):
    return (x[1][0] if isinstance(x[1], list) else x[1]).strip('"').lstrip("*")


def elements(x):
    """The members of a parallel."""
    return [y for y in x[1:] if isinstance(y, list)]


def members(pattern):
    return elements(pattern) if head(pattern) == "parallel" else [pattern]


def note_list(x):
    """The notes of an insn, a chain (kind value (kind value (nil))), one at a time."""
    while isinstance(x, list) and len(x) >= 2:
        yield x
        x = x[2] if len(x) > 2 else None


def analyze(info):
    """Registers set and used, register weight, and a few flags."""
    sets, uses, plain = set(), set(), []

    def use(x):
        h = head(x)
        if h == "reg":
            uses.add(reg_id(x))
        elif h is not None:
            for y in x[1:]:
                use(y)

    def dest(x, is_set):
        h = head(x)
        if h == "reg":
            sets.add(reg_id(x))
            if is_set:
                plain.append(reg_id(x))
        elif h == "subreg" and head(x[1]) == "reg":
            sets.add(reg_id(x[1]))
        elif h in ("strict_low_part", "zero_extract", "sign_extract"):
            dest(x[1], False)
            use(x[1])
            for y in x[2:]:
                use(y)
        elif h not in ("pc", "cc0", "scratch"):
            use(x)

    pattern = info["pattern"]
    for x in members(pattern):
        h = head(x)
        if h == "set":
            dest(x[1], True)
            use(x[2])
        elif h == "clobber":
            dest(x[1], False)
        else:
            use(x[1] if h == "use" else x)
    info["is_call"] = info["kind"] == "call_insn"
    if info["is_call"]:
        use(info["usage"])
    # find_pre_sched_live: +1 for each SET or CLOBBER in the pattern (whatever it sets), -1 for each REG_DEAD or
    # REG_UNUSED note that names a register.
    made = sum(1 for x in members(pattern) if head(x) in ("set", "clobber"))
    deaths = [reg_id(n[1]) for n in note_list(info["notes"]) if n[0] in DEATH and head(n[1]) == "reg"]
    info.update(sets=sets, uses=uses, plain=plain, made=made, deaths=deaths, weight=made - len(deaths),
                jmpreg=jumps_through_register(info))


def jumps_through_register(info):
    """rs6000 `jmpreg` insns: an indirect call, a jump through a register (a switch table), a return."""
    for x in members(info["pattern"]):
        if info["kind"] == "call_insn":
            call = x[2] if head(x) == "set" else x
            if head(call) == "call":
                return head(call[1][1]) != "symbol_ref"
        elif info["kind"] == "jump_insn":
            if head(x) == "return":
                return True
            if head(x) == "set" and head(x[1]) == "pc":
                return head(x[2]) not in ("if_then_else", "label_ref")
    return False


def short(x):
    """A compact one-line rendering of an RTL expression, for insns that have no line of assembly."""
    if not isinstance(x, list):
        return x
    h = head(x)
    if h == "reg":
        return x[2] if len(x) > 2 and isinstance(x[2], str) else "p" + x[1]
    if h == "const_int":
        return str(int(x[1])) if -256 < int(x[1]) < 256 else hex(int(x[1]) & 0xFFFFFFFF)
    if h == "symbol_ref":
        return symbol(x)
    if h == "mem":
        return "[" + short(x[1]) + "]"
    if h == "set":
        return short(x[1]) + " = " + short(x[2])
    ops = {"plus": "+", "minus": "-", "mult": "*", "and": "&", "ior": "|", "xor": "^", "ashift": "<<", "lshiftrt": ">>",
           "ashiftrt": ">>", "div": "/"}
    if h in ops:
        return short(x[1]) + ops[h] + short(x[2])
    if h == "parallel":
        return "; ".join(short(y) for y in elements(x))
    if h in ("clobber", "use", "call", "high"):
        return h + " " + short(x[1])
    if h == "lo_sum":
        return short(x[1]) + "+low " + short(x[2])
    return str(h) + "(" + ",".join(short(y) for y in x[1:] if isinstance(y, list)) + ")"


# ---------------------------------------------------------------- the scheduler's trace

ROW = re.compile(r"^;;\s+(\+?)\s*(\d+)\s+(-?\d+)\s+(-?\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s*-\s*(\d+)\s+(.*?)\t: ?(.*)$")


def trace(path, fn):
    """The blocks of one scheduling pass: table rows, every cycle's ready list and what was issued."""
    blocks, cur, table_of = [], None, None
    for line in function_section(path, fn).splitlines():
        m = re.match(r"^;;\s+-- basic block (\d+) from (\d+) to (\d+) -- (before|after) reload", line)
        if m:
            cur = {"index": int(m.group(1)), "head": int(m.group(2)), "tail": int(m.group(3)), "rows": {}, "order": [],
                   "cycles": [], "issued": [], "ready_first": {}, "elsewhere": {}, "moved": set()}
            blocks.append(cur)
            table_of = cur["index"]
            continue
        if cur is None:
            continue
        if not line.startswith(";;"):
            if line.startswith("("):
                break
            continue
        m = re.match(r"^;;\s+--- Region Dependences --- b (\d+) bb", line)
        if m:
            table_of = int(m.group(1))   # a multi-block region prints every block's table under each block
            continue
        m = ROW.match(line)
        if m and not cur["cycles"]:
            row = {"code": int(m.group(3)), "prio": int(m.group(6)), "cost": int(m.group(7)), "unit": m.group(10).strip(),
                   "fwd": [int(t) for t in m.group(11).split()]}
            if table_of == cur["index"]:
                cur["rows"][int(m.group(2))] = row
                cur["order"].append(int(m.group(2)))
            else:
                cur["elsewhere"][int(m.group(2))] = row
            continue
        m = re.match(r"^;;\tReady list \(t =\s*(\d+)\):\s*(.*)$", line)
        if m:
            ready = [int(t.split("/")[0]) for t in m.group(2).split()]
            for uid in ready:
                if uid not in cur["rows"] and uid in cur["elsewhere"]:   # the compiler is moving it into this block
                    cur["rows"][uid] = cur["elsewhere"][uid]
                    cur["order"].append(uid)
                    cur["moved"].add(uid)
                cur["ready_first"].setdefault(uid, int(m.group(1)))
            cur["cycles"].append({"clock": int(m.group(1)), "ready": ready, "issued": [], "put_back": {}})
            continue
        if not cur["cycles"]:
            continue
        m = re.search(r"--> scheduling insn <<<(\d+)>>>", line)
        if m:
            cur["cycles"][-1]["issued"].append(int(m.group(1)))
            cur["issued"].append((int(m.group(1)), cur["cycles"][-1]["clock"]))
            continue
        m = re.search(r"Ready-->Q: insn (\d+): queued for (\d+) cycles", line)
        if m:
            cur["cycles"][-1]["put_back"][int(m.group(1))] = int(m.group(2))
    for b in blocks:
        last = None
        for cyc in b["cycles"]:
            cyc["last"] = last   # the insn issued last before this cycle's sort
            last = cyc["issued"][-1] if cyc["issued"] else last
        b["clock"] = dict(b["issued"])
        b["seq"] = {uid: i for i, (uid, _) in enumerate(b["issued"])}
        b["luid"] = {uid: i for i, uid in enumerate(b["order"])}
        b["back"] = {uid: [] for uid in b["rows"]}
        for uid in b["order"]:
            for nxt in b["rows"][uid]["fwd"]:
                if nxt in b["back"]:
                    b["back"][nxt].append(uid)
    return blocks


# ---------------------------------------------------------------- the rules

RULES = ["priority", "register weight", "independence from the insn issued last", "number of dependents", "original position"]


class Pass:
    def __init__(self, number, blocks, rtl, links, live_start):
        self.number, self.blocks, self.rtl, self.live_start, self.links = number, blocks, rtl, live_start, links
        self.block_of = {uid: b for b in blocks for uid in b["rows"] if uid not in b["moved"] or uid in b["seq"]}
        self.nsets, self.raised = {}, {}
        for info in rtl.values():
            for r in info["sets"]:
                self.nsets[r] = self.nsets.get(r, 0) + 1
        for b in blocks:
            self.walk(b)
        self.checks = {"priorities": [0, 0], "ready times": [0, 0], "ready-list orders": [0, 0]}
        self.bad_prio, self.bad_order = set(), []
        for b in blocks:
            self.check(b)

    def walk(self, b):
        """find_pre_sched_live: start from the registers live at the block's start (the dump before the pass prints
        them); a set makes a register live, a call makes every call-clobbered one live, a REG_DEAD or REG_UNUSED
        note ends it."""
        live = set(self.live_start.get(b["index"], ()))
        for uid in b["order"]:
            info = self.rtl.get(uid)
            if info is None or uid in b["moved"]:
                continue
            live |= info["sets"]
            if info["is_call"]:
                live |= CALL_CLOBBERED
            live -= set(info["deaths"])
        b["live_end"] = live

    # ---- dependence kind and latency

    def true_dependence(self, a, nxt):
        """Whether insn nxt uses what the earlier insn a produces. The compiler prints the kind of every
        dependence in the dump it writes after the pass."""
        return self.links.get((a, nxt)) == ""

    def link_cost(self, b, a, nxt):
        """insn_cost with rs6000_adjust_cost: a true dependence costs the producer's latency, or 4 into a jump or
        call through a register; an order-only dependence costs 1, and so does any dependence into an insn the
        machine description doesn't recognise (a USE, inline asm: code -1 in the table)."""
        info = self.rtl.get(nxt)
        if not self.true_dependence(a, nxt) or info is None or b["rows"][nxt]["code"] < 0:
            return 1
        return 4 if info["jmpreg"] else b["rows"][a]["cost"]

    # ---- ranking

    def birthing(self, b, uid):
        """birthing_insn_p: the insn sets a register that has no other set in the function and is live at the end
        of the block."""
        return any(self.nsets.get(r) == 1 and r in b["live_end"] for r in self.rtl.get(uid, {}).get("plain", ()))

    def priority(self, b, uid):
        """The priority the sort sees. adjust_priority, first pass only: when an insn becomes ready and it is a
        birthing insn, its priority is raised to that of the insn whose issue made it ready."""
        key = (b["index"], uid)
        if key not in self.raised:
            prio = b["rows"][uid]["prio"]
            preds = [q for q in b["back"][uid] if q in b["seq"]]
            if self.number == 1 and preds and self.birthing(b, uid):
                prio = max(prio, self.priority(b, max(preds, key=lambda q: b["seq"][q])))
            self.raised[key] = prio
        return self.raised[key]

    def weight(self, uid):
        return self.rtl[uid]["weight"] if self.number == 1 and uid in self.rtl else 0

    def rank(self, b, last, uid):
        waits = last is not None and uid in b["rows"][last]["fwd"] and self.link_cost(b, last, uid) > 1
        return (self.priority(b, uid), -self.weight(uid), not waits, len(b["rows"][uid]["fwd"]), -b["luid"][uid])

    def decided_by(self, b, last, x, y):
        """(rule, x's value, y's value, whether the rule puts x ahead) for the first rule that separates them."""
        rx, ry = self.rank(b, last, x), self.rank(b, last, y)
        shown = [lambda r: r[0], lambda r: -r[1], lambda r: "independent" if r[2] else "waits on it", lambda r: r[3], lambda r: -r[4]]
        for i, name in enumerate(RULES):
            if rx[i] != ry[i]:
                return (name, shown[i](rx), shown[i](ry), rx[i] > ry[i])
        return ("nothing", 0, 0, False)

    def check(self, b):
        rows = b["rows"]
        for uid in b["order"]:
            if uid in b["moved"]:
                continue
            links = [self.link_cost(b, uid, n) + rows[n]["prio"] for n in rows[uid]["fwd"] if n in rows and n not in b["moved"]]
            self.checks["priorities"][1] += 1
            # No dependent at all: the insn's own latency. Dependents only in other blocks of the region: 0.
            if (max(links) if links else 0 if rows[uid]["fwd"] else rows[uid]["cost"]) == rows[uid]["prio"]:
                self.checks["priorities"][0] += 1
            else:
                self.bad_prio.add(uid)
            preds = [q for q in b["back"][uid] if q in b["clock"]]
            if preds and uid in b["ready_first"]:
                tick = max(b["clock"][q] + self.link_cost(b, q, uid) for q in preds)
                clocks = [c["clock"] for c in b["cycles"] if c["clock"] >= tick]
                self.checks["ready times"][1] += 1
                self.checks["ready times"][0] += bool(clocks) and b["ready_first"][uid] == clocks[0]
        for cyc in b["cycles"]:
            if len(cyc["ready"]) > 1 and not b["moved"] & set(cyc["ready"]):
                self.checks["ready-list orders"][1] += 1
                mine = sorted(cyc["ready"], key=lambda u: self.rank(b, cyc["last"], u))
                if mine == cyc["ready"]:
                    self.checks["ready-list orders"][0] += 1
                else:
                    self.bad_order.append((b["index"], cyc["clock"]))
                    cyc["rules"] = mine

    def chain(self, b, uid):
        """The longest-latency path from uid to the end of the block: [(uid, latency of the link to the next)]."""
        out, rows = [], b["rows"]
        while True:
            best = None
            for nxt in rows[uid]["fwd"]:
                if nxt in rows and nxt not in b["moved"]:
                    c = self.link_cost(b, uid, nxt)
                    if c + rows[nxt]["prio"] == rows[uid]["prio"] and (best is None or b["luid"][nxt] < b["luid"][best[0]]):
                        best = (nxt, c)
            out.append((uid, best[1] if best else None))
            if best is None:
                return out
            uid = best[0]


# ---------------------------------------------------------------- compile and join

def compile_with_trace(src, out):
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("base.*"):
        old.unlink()
    (out / "base.i").write_text(ms.preprocess(Path(src).read_text()))
    r = decomp.run_compiler([ms.WIBO, ms.CC1, "-O2", "-quiet", "-da", "-fsched-verbose-5", "-dp", "base.i", "-o", "base.s"],
                            env=ms.ENV, cwd=out)
    if r.returncode or not (out / "base.s").exists():
        sys.exit(f"compile failed:\n{r.stdout}{r.stderr}"[-3000:])
    r = subprocess.run([ms.AS, "-mgekko", "base.s", "-o", "base.o"], capture_output=True, cwd=out, text=True)
    if r.returncode:
        sys.exit("assembler failed:\n" + r.stderr[-2000:])


def assembly(out, fn):
    """The function's instructions as [{'text', 'uid', 'norm'}], in output order."""
    lines, inside = [], False
    for line in (out / "base.s").read_text().splitlines():
        if line.startswith(fn + ":"):
            inside = True
            continue
        if inside and re.match(r"^\.Lfe\d+:|^\t\.size\t", line):
            break
        if not inside or not line.startswith("\t") or line.startswith("\t."):
            continue
        m = re.search(r"\s#\s(\d+)\t(\S+)\t\[length = (\d+)\]\s*$", line)
        lines.append({"text": re.sub(r"\s+", " ", re.sub(r"\s+#.*$", "", line).strip()), "uid": int(m.group(1)) if m else None,
                      "length": int(m.group(3)) if m else 0, "branch": bool(m) and m.group(2).startswith("jump")})
    # A pattern that prints several instructions carries its insn number on the last one only.
    for i, line in enumerate(lines):
        if line["uid"] is not None and line["length"] > 4 and not line["branch"]:
            for k in range(i - 1, max(i - line["length"] // 4, -1), -1):
                if lines[k]["uid"] is None:
                    lines[k]["uid"] = line["uid"]
    dis = subprocess.run([decomp.OBJDUMP, "-dr", "-M", "gekko", out / "base.o"], capture_output=True, text=True).stdout
    found, cur = [], False
    for line in dis.splitlines():
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            cur = m.group(1) == fn
        elif cur and (m := re.match(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)):
            found.append([m.group(1).split("#")[0].split("<")[0].strip(), False])
        elif cur and "R_PPC" in line and found:
            found[-1][1] = True
    if len(found) != len(lines):
        print(f"note: {len(lines)} assembly lines but {len(found)} instructions; the comparison with the original is unreliable")
    for i, line in enumerate(lines):
        line["norm"] = decomp.norm(*found[i]) if len(found) == len(lines) else line["text"]
    return lines


class Draft:
    def __init__(self, src, fn, out):
        self.fn, self.out = fn, out
        compile_with_trace(src, out)
        self.asm = assembly(out, fn)
        dump = lambda *names: next(out / f"base.i.{n}" for n in names if (out / f"base.i.{n}").exists())

        def rtl(before, after, blocks):
            """The insns as they were before the pass, and the dependence kinds the pass printed after it."""
            insns, post = rtl_insns(before, fn), rtl_insns(out / after, fn)
            links = {(a, uid): kind for uid, info in post.items() for a, kind in info["links"].items()}
            # The scheduler splits some insns itself before it starts (an int-to-float conversion becomes six
            # insns, a large constant two), so those exist only in the dump written after the pass, where the
            # death notes are already the new ones. Keep the deaths of the registers the split created, and
            # give each register that died in a replaced insn to the last new insn of that block that uses it.
            new = {uid: info for uid, info in post.items() if uid not in insns}
            position = {uid: i for b in blocks for i, uid in enumerate(b["order"])}
            created = set().union(*(info["sets"] for info in new.values())) if new else set()
            for info in new.values():
                info["deaths"] = [r for r in info["deaths"] if r in created]
            for uid, old in insns.items():
                if uid not in post:
                    for r in set(old["deaths"]) - created:
                        users = [info for info in new.values() if info["block"] == old["block"] and r in info["uses"] | info["sets"]]
                        if users:
                            max(users, key=lambda info: position.get(info["uid"], 0))["deaths"].append(r)
            for info in new.values():
                info["weight"] = info["made"] - len(info["deaths"])
            return {**{uid: info for uid, info in insns.items() if uid in post}, **new}, links

        before1, before2 = dump("regmove", "combine", "flow"), dump("flow2", "greg")
        trace1, trace2 = trace(out / "base.i.sched", fn), trace(out / "base.i.sched2", fn)
        self.passes = [Pass(1, trace1, *rtl(before1, "base.i.sched", trace1), live_at_start(before1, fn)),
                       Pass(2, trace2, *rtl(before2, "base.i.sched2", trace2), {})]
        self.asm_of = {}
        for i, line in enumerate(self.asm):
            if line["uid"] is not None:
                self.asm_of[line["uid"]] = i

    def describe(self, uid, p=None):
        i = self.asm_of.get(uid)
        if i is not None:
            return f"{uid} `{self.asm[i]['text']}`"
        for q in ([p] if p else []) + self.passes[::-1]:
            if uid in q.rtl:
                return f"{uid} ({short(q.rtl[uid]['pattern'])[:60]})"
        return str(uid)

    # ---------------- reports

    def summary(self):
        lines = [f"{self.fn}: {len(self.asm)} instructions; dumps and report.txt in {self.out}"]
        for p in self.passes:
            done = ", ".join(f"{ok}/{n} {name}" for name, (ok, n) in p.checks.items())
            lines.append(f"  pass {p.number}: {len(p.blocks)} blocks; the rules reproduce {done}")
            if p.bad_order:
                lines.append("    orders not reproduced at (block, clock): " + ", ".join(f"({b},{t})" for b, t in p.bad_order[:12]))
            moved = sorted(uid for b in p.blocks for uid in b["moved"] if uid in b["seq"])
            if moved:
                lines.append(f"    insns the compiler moved into an earlier block (not explained here): {moved[:12]}")
        return "\n".join(lines)

    def listing(self):
        out = ["  #  insn | pass 1: blk@clock prio wgt | pass 2: blk@clock prio | assembly"]
        for i, line in enumerate(self.asm):
            uid, cells = line["uid"], []
            for p in self.passes:
                b = p.block_of.get(uid)
                if b is None:
                    cells.append("")
                elif p.number == 1:
                    cells.append(f"{b['index']:3}@{b['clock'].get(uid, 0):<4} {b['rows'][uid]['prio']:4} {p.weight(uid):3}")
                else:
                    cells.append(f"{b['index']:3}@{b['clock'].get(uid, 0):<4} {b['rows'][uid]['prio']:4}")
            out.append(f"{i:3} {uid if uid is not None else '':>5} | {cells[0]:25} | {cells[1]:22} | {line['text']}")
        return "\n".join(out)

    def block_report(self, index):
        out = []
        for p in self.passes:
            for b in p.blocks:
                if b["index"] != index:
                    continue
                out.append(f"== pass {p.number}, block {index} (insns {b['head']}..{b['tail']}) ==")
                out.append("  insn prio cost wgt   waits for -> needed by   what")
                out.append("  (! the rules give another priority; ^ raised when it became ready; > moved in from a later block)")
                for uid in b["order"]:
                    row = b["rows"][uid]
                    mark = ">" if uid in b["moved"] else "!" if uid in p.bad_prio else "^" if p.priority(b, uid) != row["prio"] else " "
                    out.append(f"{uid:6}{row['prio']:5}{row['cost']:5}{p.weight(uid):4} {mark} {b['back'][uid]} -> "
                               f"{[n for n in row['fwd'] if n in b['rows']]}   {self.describe(uid, p)}")
                out.append("  cycles: the compiler issues from the RIGHT end of each ready list, two a cycle")
                for cyc in b["cycles"]:
                    back = [f"{u} (+{n})" for u, n in cyc["put_back"].items()]
                    out.append(f"  t={cyc['clock']:<3} ready {cyc['ready']}  issued {cyc['issued']}"
                               + (f"  put back {back}" if back else "")
                               + (f"  !! the rules give {cyc['rules']}" if "rules" in cyc else ""))
        return "\n".join(out) or f"no block {index}"

    def why(self, x, y):
        """Why insn x and insn y come out in the order they do, last pass first."""
        out = []
        ax, ay = self.asm_of.get(x), self.asm_of.get(y)
        if ax is not None and ay is not None:
            first, second = (x, y) if ax < ay else (y, x)
            out.append(f"In this build {self.describe(first)} comes before {self.describe(second)}.")
        for p in self.passes[::-1]:
            bx, by = p.block_of.get(x), p.block_of.get(y)
            if bx is None or by is None:
                out.append(f"pass {p.number}: insn {x if bx is None else y} is not in this pass"
                           + (" (register allocation created it later)" if p.number == 1 else ""))
                continue
            if bx is not by:
                out.append(f"pass {p.number}: they are in different blocks ({bx['index']} and {by['index']})")
                continue
            b = bx
            if x not in b["seq"] or y not in b["seq"]:
                out.append(f"pass {p.number}, block {b['index']}: the trace has no issue line for one of them")
                continue
            first, second = (x, y) if b["seq"][x] < b["seq"][y] else (y, x)
            kept = b["luid"][first] < b["luid"][second]
            out.append(f"pass {p.number}, block {b['index']}: {first} is issued at clock {b['clock'][first]}, {second} at clock "
                       f"{b['clock'][second]}. Going into this pass, {first} was {'before' if kept else 'AFTER'} {second}.")
            reason = self.reason(p, b, first, second)
            if p.number == 2 and kept and x in self.passes[0].block_of and y in self.passes[0].block_of:
                out.append("  It keeps the order pass 1 left: " + reason[0])
            else:
                out.extend("  " + line for line in reason)
        return "\n".join(out)

    def reason(self, p, b, first, second):
        out, rows = [], b["rows"]
        t = b["clock"][first]
        cyc = next(c for c in b["cycles"] if c["clock"] == t)
        ready = cyc["ready"]
        if {first, second} & b["moved"]:
            out.append("One of them was moved in from a later block of the same region; that choice is not explained here. "
                       f"The compiler's ready list at clock {t} was {ready}.")
            return out
        if second not in ready:
            out.append(f"{second} was not ready at clock {t}; it first appears in the ready list at clock {b['ready_first'].get(second)}.")
            waits = sorted(((b["clock"][q] + p.link_cost(b, q, second), q, p.link_cost(b, q, second))
                            for q in b["back"][second] if q in b["clock"]), reverse=True)
            for tick, q, c in waits[:4]:
                kind = "uses its result" if p.true_dependence(q, second) else "order only"
                out.append(f"it waits for {self.describe(q, p)}: issued at clock {b['clock'][q]}, latency {c} ({kind}), "
                           f"so ready from clock {tick}" + ("   <- held it" if tick > t else ""))
            late = [q for tick, q, c in waits if tick > t]
            if late:
                worst = max(late, key=lambda u: b["clock"][u])
                out.append(f"To flip them, {second} must stop depending on {worst}"
                           + ("." if worst == first else f", or {worst} must be issued earlier (--why {worst} {first})."))
                if self.stores(p, worst) and self.loads(p, second) and p.true_dependence(worst, second):
                    out.append(f"{worst} is a store and {second} a load, and the compiler assumes they may overlap. It knows a "
                               "struct field (`p->field`) can't overlap a plain global or other fixed scalar; an access "
                               "through a cast pointer (`*(f32 *)((u8 *)p + N)`) may overlap anything. Check how both are "
                               "written in the source.")
            return out
        if ready.index(first) < ready.index(second):
            if second in cyc["put_back"]:
                out.append(f"{second} ranked higher at clock {t}, but its unit ({rows[second]['unit']}) was busy: it was put back "
                           f"for {cyc['put_back'][second]} cycle(s) and {first} went first.")
            else:
                out.append(f"Both were ready at clock {t}; the list was {ready} and {cyc['issued']} were issued, {first} first.")
            return out
        name, vf, vs, agrees = p.decided_by(b, cyc["last"], first, second)
        if not agrees:
            out.append(f"Both were ready at clock {t} and the compiler ranked {first} higher, but the rules here disagree "
                       f"({name}: {vf} against {vs}). Trust the compiler's list: {ready}.")
            return out
        out.append(f"Both were ready at clock {t}; {first} ranked higher on {name}: {vf} against {vs}.")
        if name == "priority":
            for uid in (first, second):
                table = rows[uid]["prio"]
                if p.priority(b, uid) != table:
                    made_ready = max((q for q in b["back"][uid] if q in b["seq"]), key=lambda q: b["seq"][q])
                    out.append(f"{uid}'s own priority is {table}. It was raised to {p.priority(b, uid)} when {made_ready} was issued "
                               f"and made it ready, because it creates a register that is set nowhere else and is still "
                               f"live at the end of the block (first pass only).")
                else:
                    out.append(f"{uid}'s priority {table} is the latency of the path " + self.chain_text(p, b, uid)
                               + ("  (the rules give another number for this one; the compiler's is shown)" if uid in p.bad_prio else ""))
            out.append(f"To flip them, give {second} a path at least as long (something later that depends on it: a load "
                       f"after a store it may alias, a use of its result) or shorten {first}'s.")
        elif name == "register weight":
            out.append("Weight is the SETs and CLOBBERs in an insn minus the registers whose last use it is (first pass "
                       "only); lower goes first. Making an insn the last use of a value lowers its weight.")
        elif name == "original position":
            out.append("A tie on every rule, so the one that came first going into this pass wins. "
                       + ("Going into pass 2 that is pass 1's order: see pass 1 below." if p.number == 2
                          else "Going into pass 1 that is the order the statements and their operands were expanded in."))
        elif name == "number of dependents":
            out.append(f"{first} has {[n for n in rows[first]['fwd'] if n in rows]} waiting on it, {second} has "
                       f"{[n for n in rows[second]['fwd'] if n in rows]}.")
        else:
            out.append(f"{second} uses the result of {cyc['last']}, the insn issued just before, and that result takes more "
                       f"than one cycle; {first} does not wait on it.")
        return out

    @staticmethod
    def stores(p, uid):
        return any(head(x) == "set" and head(x[1]) == "mem" for x in members(p.rtl[uid]["pattern"])) if uid in p.rtl else False

    @staticmethod
    def loads(p, uid):
        return any(head(x) == "set" and head(x[1]) != "mem" and "mem" in str(x[2]) for x in members(p.rtl[uid]["pattern"])) \
            if uid in p.rtl else False

    def chain_text(self, p, b, uid):
        steps = p.chain(b, uid)
        text = " ".join(self.describe(node, p) + (f" -{cost}->" if cost is not None else "") for node, cost in steps[:8])
        return text + (" ..." if len(steps) > 8 else "")

    def compare(self, limit):
        """Where the draft's instruction order differs from the original, and the scheduler's reason."""
        try:
            want = decomp.original(self.fn)
        except (SystemExit, Exception):
            want = []
        if not want:
            return "no original to compare with (the name is unknown, or there is no build)"
        w, g = [n for n, _ in want], [line["norm"] for line in self.asm]
        if w == g:
            return "the instructions match the original"
        out = ["Differences (original -> this build):"]
        for tag, a, b, c, d in difflib.SequenceMatcher(None, w, g, autojunk=False).get_opcodes():
            if tag != "equal":
                out.append(f"  [{a}:{b}] {[t for _, t in want[a:b]][:5]} -> [{c}:{d}] {[l['text'] for l in self.asm[c:d]][:5]}")
        pairs = self.inversions(w, g)
        if sorted(w) != sorted(g):
            out.append("The two don't have the same instructions, so this is not only the scheduler's doing. Fix the "
                       "instructions first; the order pairs below may be side effects.")
        if not pairs:
            out.append("No two instructions are merely swapped: this difference is not the scheduler's doing (or not only).")
        for n, (early, late) in enumerate(pairs):
            if n >= limit:
                out.append(f"\n... {len(pairs) - n} more out-of-order pairs (raise --limit)")
                break
            out.append(f"\nThe original has {self.describe(late)} BEFORE {self.describe(early)}.")
            out.append(self.why(early, late))
        return "\n".join(out)

    def inversions(self, w, g):
        """Pairs (x, y) this build issues in the order x, y where the original has y before x; nearest pairs first."""
        where, used, position = {}, set(), {}
        for i, n in enumerate(w):
            where.setdefault(n, []).append(i)
        for j, n in enumerate(g):
            options = [i for i in where.get(n, []) if i not in used]
            if options:
                position[j] = min(options, key=lambda i: abs(i - j))
                used.add(position[j])
        pairs, seen, js = [], set(), sorted(position)
        # First the plain case: the same instructions in another order. At the first place where this build has
        # x and the original has y, ask about x and y.
        at = {i: j for j, i in position.items()}
        if len(w) == len(g):
            for j in js:
                k = at.get(j)
                if position[j] != j and k is not None and k > j:
                    x, y = self.asm[j]["uid"], self.asm[k]["uid"]
                    if x is not None and y is not None and x not in seen and y not in seen:
                        seen.update((x, y))
                        pairs.append((x, y))
        if pairs:
            return pairs
        for a, j in enumerate(js):
            for k in js[a + 1:a + 16]:
                x, y = self.asm[j]["uid"], self.asm[k]["uid"]
                if position[k] < position[j] and x is not None and y is not None and x not in seen and y not in seen \
                        and any(p.block_of.get(x) is not None and p.block_of.get(x) is p.block_of.get(y) for p in self.passes):
                    seen.update((x, y))
                    pairs.append((x, y))
                    break
        return pairs


def selftest_one(path):
    import shutil
    import tempfile
    out = Path(tempfile.mkdtemp(prefix="prodg_sched_"))
    try:
        draft = Draft(path, re.search(r"fn_[0-9A-F]{8}", Path(path).name).group(0), out)
        return [p.checks for p in draft.passes], [bool(p.bad_order) for p in draft.passes]
    except (SystemExit, Exception) as error:
        return str(error)[:80], None
    finally:
        shutil.rmtree(out, ignore_errors=True)


def selftest(count):
    """How much of what the compiler printed the rules reproduce, over `count` linked game sources."""
    import random
    from concurrent.futures import ProcessPoolExecutor
    files = sorted(str(f) for f in (ROOT / "src/game").glob("fn_*.c"))
    random.Random(1).shuffle(files)
    totals, failed, wrong = {}, 0, 0
    with ProcessPoolExecutor(4) as pool:
        for checks, bad in pool.map(selftest_one, files[:count], chunksize=4):
            if bad is None:
                failed += 1
                continue
            wrong += any(bad)
            for number, check in enumerate(checks, 1):
                for name, (ok, n) in check.items():
                    got = totals.setdefault((number, name), [0, 0])
                    got[0] += ok
                    got[1] += n
    print(f"{min(count, len(files)) - failed} functions ({failed} did not compile on their own)")
    for number in (1, 2):
        print(f"  pass {number}: " + ", ".join(f"{ok}/{n} {name}" for (k, name), (ok, n) in totals.items() if k == number))
    print(f"  functions with a ready-list order the rules don't reproduce: {wrong}")
    return wrong == 0


def main():
    args = sys.argv[1:]
    if args[:1] == ["--selftest"]:
        sys.exit(0 if selftest(int(args[1]) if len(args) > 1 else 300) else 1)
    if not args or args[0].startswith("-"):
        sys.exit(__doc__)
    src = Path(args[0]).resolve()

    def option(name, count=1):
        return args[args.index(name) + 1:args.index(name) + 1 + count] if name in args else None

    fn = (option("--fn") or [None])[0]
    if fn is None:
        m = re.search(r"fn_[0-9A-F]{8}", src.name)
        if not m:
            sys.exit("give --fn NAME: the file name has no fn_XXXXXXXX in it")
        fn = m.group(0)
    out = Path((option("--out") or [ROOT / "build/wip/sched" / src.stem])[0]).resolve()
    draft = Draft(src, fn, out)
    report = [draft.summary(), ""]
    if "--list" in args:
        report.append(draft.listing())
    if option("--block"):
        report.append(draft.block_report(int(option("--block")[0])))
    if option("--why", 2):
        report.append(draft.why(*(int(t) for t in option("--why", 2))))
    if not any(o in args for o in ("--list", "--block", "--why")):
        report.append(draft.compare(int((option("--limit") or [3])[0])))
    text = "\n".join(report)
    (out / "report.txt").write_text(text + "\n\n" + draft.listing() + "\n")
    print(text)


if __name__ == "__main__":
    main()
