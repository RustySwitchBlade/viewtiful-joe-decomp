#!/usr/bin/env python3
"""Write the progress tables in README.md and docs/status.md from build/GVJE08/report.json.

  python3 tools/update_status.py          rewrite them
  python3 tools/update_status.py --check  exit 1 if they don't match the report

Only the text between the <!-- progress:start --> and <!-- progress:end --> markers is generated.
Don't write progress numbers anywhere else: tables kept by hand drifted out of date.
"""
import json
import re
import sys
from pathlib import Path

import game

ROOT = Path(__file__).resolve().parents[1]
REPORT = game.BUILT / "report.json"
BLOCK = re.compile(r"(<!-- progress:start -->\n).*?(<!-- progress:end -->)", re.S)


def numbers():
    report = json.loads(REPORT.read_text())
    measures = report["measures"]
    result = {
        "code": int(measures["matched_code"]), "code_total": int(measures["total_code"]),
        "functions": measures["matched_functions"], "functions_total": measures["total_functions"],
        "data": int(measures["matched_data"]), "data_total": int(measures["total_data"]),
        "units": measures["complete_units"], "units_total": measures["total_units"],
    }
    for category in report["categories"]:
        m = category["measures"]
        result[category["id"]] = (int(m["matched_code"]), int(m["total_code"]), m["matched_functions"], m["total_functions"])
    return result


def percent(part, whole):
    value = part / whole * 100
    if 0 < part < whole:  # as in project.py: only nothing reads 0.00%, and only everything reads 100.00%
        value = max(0.01, min(value, 99.99))
    return f"{value:.2f}%"


def table(n):
    return "\n".join([
        "| Measure | Matched | Total | % |",
        "|---|---|---|---|",
        f"| Code | {n['code']:,} B | {n['code_total']:,} B | {percent(n['code'], n['code_total'])} |",
        f"| Functions | {n['functions']:,} | {n['functions_total']:,} | {percent(n['functions'], n['functions_total'])} |",
        f"| Data | {n['data']:,} B | {n['data_total']:,} B | {percent(n['data'], n['data_total'])} |",
        f"| Units complete | {n['units']:,} | {n['units_total']:,} | {percent(n['units'], n['units_total'])} |",
    ])


def status_block(n):
    sdk, game, codec = n["sdk"], n["game"], n["codec"]
    return "\n".join([
        table(n),
        "",
        f"- **SDK code**: {percent(sdk[0], sdk[1])} ({sdk[0]:,} / {sdk[1]:,} bytes, {sdk[2]} / {sdk[3]} functions).",
        f"- **HVQM4 codec**: {codec[0]:,} / 23,532 bytes, {codec[2]} / 37 functions, built with CodeWarrior rather than ProDG.",
        f"- **Game code linked so far**: {game[0]:,} bytes, {game[2]:,} functions. The report's \"Game Code\" category",
        "  only counts configured units, so it always reads 100%; the overall code percentage above is the honest number.",
    ])


FILES = {"README.md": table, "docs/status.md": status_block}


def generate(path, render, n):
    text = (ROOT / path).read_text()
    if not BLOCK.search(text):
        sys.exit(f"{path}: no progress markers")
    return text, BLOCK.sub(lambda m: f"{m.group(1)}{render(n)}\n{m.group(2)}", text)


def main():
    check = "--check" in sys.argv
    n = numbers()
    stale = []
    for path, render in FILES.items():
        old, new = generate(path, render, n)
        if old != new:
            stale.append(path)
            if not check:
                (ROOT / path).write_text(new)
    if check and stale:
        sys.exit(f"out of date: {', '.join(stale)}")
    print(f"{n['functions']:,} / {n['functions_total']:,} functions, {n['code']:,} / {n['code_total']:,} bytes "
          f"({percent(n['code'], n['code_total'])})" + (f"; updated {', '.join(stale)}" if stale and not check else ""))


if __name__ == "__main__":
    if sys.argv[1:] not in ([], ["--check"]):
        sys.exit(__doc__)
    main()
