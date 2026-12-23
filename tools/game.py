"""What the tools need to know about this game. To use them for another game, change this file first.

The other tools read these names and don't repeat them. A few know more about this game than what is here:
autogen_game.py and match_search.py name some of its globals, fields and functions, update_status.py has the
video codec's totals, and probe.c, the test_*.py and the verify_*.py files use functions of the game.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GVJE08"  # the game ID, which names the folders in config/, orig/ and build/

CONFIGURE = ROOT / "configure.py"
CONFIG = ROOT / "config" / VERSION
SPLITS = CONFIG / "splits.txt"
SYMBOLS = CONFIG / "symbols.txt"
DOL = ROOT / "orig" / VERSION / "sys/main.dol"  # the original, from the user's own disc
SHA1 = (CONFIG / "build.sha1").read_text().split()[0]  # the original's, which the build has to reproduce
BUILT = ROOT / "build" / VERSION  # what the build writes: asm/ and obj/ from the original, src/ from the sources

# r13 and r2 as the startup code sets them. lbl_803381B0 is reached through r13 at -0x74B0.
SDA_BASE = 0x8033F660
SDA2_BASE = 0x8034F660

# Address ranges: the first address, and the first one after it.
GAME_CODE = (0x80003480, 0x801B02AC)  # built with ProDG; the libraries follow
CODEC_CODE = (0x801EF968, 0x801F5554)  # the HVQM4 movie codec, built with CodeWarrior
RODATA = (0x801F6B60, 0x8020E4A0)

# The compilers, as folders in build/compilers.
GAME_COMPILER = "ProDG/3.8.1"
CODEC_COMPILER = "GC/1.3.2"

# The main work struct, which show_asm.py prints as GAME.
WORK_STRUCT = "lbl_803381B0"

# Where a landing tool puts a new unit: its folder in src/, and the text in configure.py that it goes after.
GAME_UNITS = "game"
GAME_ANCHOR = '    GameLib(\n        "game",\n        [\n'
CODEC_UNITS = "hvqm4"
CODEC_ANCHOR = '    CodecLib(\n        "hvqm4",\n        [\n'
