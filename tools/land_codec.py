#!/usr/bin/env python3
"""Link matching HVQM4 codec functions, keeping them only if main.dol still matches.

  python3 tools/land_codec.py [--commit] FILE.c [FILE.c ...]

Each file is named after a function that is the first one in its source (fn_801F40D8.c) and may define
later ones too: every function it defines must be contiguous. It becomes src/hvqm4/<name>.c, with a
.text split covering what it compiles to. Run under a memory cap (`ulimit -v 6000000`).
--commit also commits them to git. A function that has a unit in splits.txt already is refused: if configure.py says
NonMatching for it, put the source in its place and change that to Matching.
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

import cw_check
import decomp
import game
import strict_check

ROOT = Path(__file__).resolve().parents[1]
SPLITS = game.SPLITS
CONFIGURE = game.CONFIGURE


def functions_in(listing):
    return re.findall(r"^[0-9a-f]+ <(\S+)>:", listing, re.M)


def split_block(unit, names):
    symbols = strict_check.symbols().by_name
    start = symbols[names[0]][1]
    end = start
    for name in names:
        section, address, size = symbols[name]
        if section != ".text" or address != end:
            sys.exit(f"{unit}: {name} isn't contiguous with the function before it")
        if taken := strict_check.unit_at(section, address):
            sys.exit(f"{name} already has a unit, {taken}")
        end = address + size
    return f"{unit}:\n\t.text       start:0x{start:08X} end:0x{end:08X}"


def add_split(text, block):
    head, _, rest = text.partition("\n\n")
    blocks = [b for b in rest.strip().split("\n\n") if b] + [block]
    start = lambda b: int(re.search(r"\.text\s+start:0x([0-9A-F]+)", b).group(1), 16) if ".text" in b else 0
    # Units without .text keep their place at the front; dtk only needs .text in address order.
    return head + "\n\n" + "\n\n".join(sorted(blocks, key=start)) + "\n"


def build_ok():
    build = subprocess.run("ulimit -v 6000000; python3 configure.py && ninja -j4 2>&1", shell=True, cwd=ROOT,
                           capture_output=True, text=True)
    digest = subprocess.run("ulimit -v 6000000; NO_COLOR=1 build/tools/dtk shasum -c "
                            f"config/{game.VERSION}/build.sha1 2>&1",
                            shell=True, cwd=ROOT, capture_output=True, text=True)
    ok = build.returncode == 0 and digest.returncode == 0 and "main.dol: OK" in digest.stdout
    if not ok:
        print(build.stdout[-1500:], digest.stdout[-300:])
    return ok


def main():
    commit = "--commit" in sys.argv
    paths = [Path(arg).resolve() for arg in sys.argv[1:] if arg != "--commit"]
    if not paths or paths[0].name.startswith("-"):
        sys.exit(__doc__)
    with decomp.build_lock():
        if commit:
            decomp.require_clean_config()
        base_splits, base_config = SPLITS.read_text(), CONFIGURE.read_text()
        splits, config, sources = base_splits, base_config, []
        for path in paths:
            listing, error = cw_check.disassemble(path)
            if listing is None:
                sys.exit(f"{path.name} doesn't compile:\n{error}")
            names = functions_in(listing)
            unit = f"{game.CODEC_UNITS}/{names[0]}.c"
            splits = add_split(splits, split_block(unit, names))
            config = config.replace(game.CODEC_ANCHOR, game.CODEC_ANCHOR + f'            Object(Matching, "{unit}"),\n', 1)
            sources.append(ROOT / "src" / unit)
        copied = [(path, target) for path, target in zip(paths, sources) if path != target]
        for path, target in copied:
            shutil.copy(path, target)
        SPLITS.write_text(splits)
        CONFIGURE.write_text(config)
        if not build_ok():
            SPLITS.write_text(base_splits)
            CONFIGURE.write_text(base_config)
            for _, target in copied:
                target.unlink()
            subprocess.run("ulimit -v 6000000; python3 configure.py && ninja -j4", shell=True, cwd=ROOT,
                           capture_output=True)
            sys.exit("build or hash failed; restored the config")
        names = ", ".join(path.stem for path in paths)
        if commit:
            changed = [SPLITS, CONFIGURE, *sources]
            subprocess.run(["git", "add", *changed], cwd=ROOT, check=True)
            subprocess.run(["git", "commit", "-q", "-m", f"Link HVQM4 functions {names}\n\nBuilt with CodeWarrior "
                            f"{game.CODEC_COMPILER}; main.dol's hash still matches.", "--", *changed], cwd=ROOT, check=True)
        print("landed", names)


if __name__ == "__main__":
    main()
