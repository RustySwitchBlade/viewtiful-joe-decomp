#!/usr/bin/env python3
"""Keep the string literals of functions the linker strips.

mwld strips unreferenced functions together with their string literals, but the game's
linker kept those strings in .data/.sdata. For each function in a unit's compiled object
that the original object doesn't have, this moves the function's emitted literals into
force-active char arrays defined just before it, so the data layout is unchanged.

Usage: python3 tools/keep_strings.py <unit>   (e.g. dolphin/dvd/dvdfs; build it first)
Literals in ASSERT* macros (compiled out in release builds) are left alone.
"""
import codecs
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import data_ranges  # noqa: E402
import find_data  # noqa: E402
import game  # noqa: E402

LITERAL = re.compile(r'"(?:[^"\\\n]|\\.)*"(?:\s*"(?:[^"\\\n]|\\.)*")*')


def functions(obj):
    return {name for _, name in data_ranges.function_starts(obj)}


def emitted_strings(obj):
    """Contents of every NUL-terminated object in the compiled .data/.sdata."""
    out = set()
    for sec in (".data", ".sdata"):
        data = find_data.section_bytes(obj, sec)
        for line in data_ranges.run("-t", obj).splitlines():
            m = re.match(r"([0-9a-f]{8}) l\s+O (\S+)\s+([0-9a-f]{8}) @\d+$", line)
            if m and m.group(2) == sec:
                off, size = int(m.group(1), 16), int(m.group(3), 16)
                out.add(data[off:off + size])
    return out


def literal_bytes(text):
    parts = re.findall(r'"((?:[^"\\\n]|\\.)*)"', text)
    return codecs.escape_decode("".join(parts).encode("latin1"))[0] + b"\0"


def in_assert(src, pos):
    """Whether the literal at pos is an argument of an ASSERT* macro (compiled out in release)."""
    depth = 0
    for i in range(pos - 1, -1, -1):
        c = src[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                return bool(re.search(r"\bASSERT\w*\s*$", src[max(0, i - 40):i]))
            depth -= 1
        elif c in ";{}":
            return False
    return False


def body_span(src, name):
    """(start of the definition's line, end of its closing brace) for a function definition."""
    m = re.search(rf"^[^\n;{{}}]*\b{re.escape(name)}\s*\([^;{{]*\)\s*\{{", src, re.M)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while True:
        if src[i] == "{":
            depth += 1
        elif src[i] == "}":
            depth -= 1
            if depth == 0:
                return m.start(), i + 1
        elif src[i] == '"':
            i = LITERAL.match(src, i).end() - 1
        i += 1


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    unit = sys.argv[1]
    source = ROOT / "src" / f"{unit}.c"
    built = game.BUILT / "src" / f"{unit}.o"
    orig = game.BUILT / "obj" / f"{unit}.o"
    stripped = functions(built) - functions(orig)
    src = source.read_text()
    # A literal that kept code also uses stays pooled; an array would duplicate it
    kept_uses = set()
    for name in functions(built) - stripped:
        if span := body_span(src, name):
            kept_uses |= {literal_bytes(m.group(0)) for m in LITERAL.finditer(src, *span)
                          if not in_assert(src, m.start())}
    emitted = emitted_strings(built) - kept_uses
    names, count = {}, 0
    for name in sorted(stripped, key=lambda n: body_span(src, n) or (0, 0), reverse=True):
        span = body_span(src, name)
        if not span:
            print(f"# {name}: definition not found", file=sys.stderr)
            continue
        start, end = span
        body, defs = src[start:end], []

        def replace(m):
            if in_assert(body, m.start()):
                return m.group(0)
            data = literal_bytes(m.group(0))
            if data not in emitted:
                return m.group(0)
            if data not in names:
                names[data] = f"{name}_str{len([d for d in names if names[d].startswith(name + '_str')])}"
                defs.append(f"static char {names[data]}[] = {m.group(0)};")
            return names[data]

        body = LITERAL.sub(replace, body)
        if defs:
            block = "#pragma push\n#pragma force_active on\n" + "\n".join(defs) + "\n#pragma pop\n\n"
            src = src[:start] + block + body + src[end:]
            count += len(defs)
    source.write_text(src)
    print(f"{unit}: kept {count} strings of {len(stripped)} stripped functions")


if __name__ == "__main__":
    main()
