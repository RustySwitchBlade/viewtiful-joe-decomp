#!/usr/bin/env python3
"""Make the compiler libm is built with: a copy of ProDG 3.8.1 whose cc1.exe behaves like an older SN build.

  python3 tools/prodg_libm.py build/compilers/ProDG/3.8.1-libm/cc1.exe     (ninja runs this)
  python3 tools/prodg_libm.py --rebuild       recompile tools/prodg_libm/code.txt from the C source (needs gcc -m32)

tools/prodg_libm/libmcc.c says what is different and why. This repository stores nothing of SN's program but some
addresses and the 30 bytes this replaces. The new program is made from the cc1.exe in build/compilers/ProDG/3.8.1,
and only if that is the one this was written for.
"""
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent / "prodg_libm"
CODE = HERE / "code.txt"
CC1_SHA1 = "0b5216d488845e7cbc59b25ca360d48b5c856c09"
BASE = 0x400000
ADDR = 0x5D6000  # the added section comes after .rsrc

# cc1.exe 3.8.1: its variables and functions that the added code uses, and where that code returns to
SYMBOLS = dict(
    reload_completed=0x5c74e8, rs6000_cpu=0x5d2fb0, const0=0x5d29e0, tree_code_type=0x5b14a0,
    next_nonnote_insn=0x46d5a0, next_active_insn=0x46d640, prev_active_insn=0x46d690, single_set=0x542290,
    gen_reg_rtx=0x46b520, get_insns=0x46d4d0, emit_insns_after=0x46e050, simplejump_p=0x4fe600,
    side_effects_p=0x5437b0, may_trap_p=0x5438b0, rtx_cost=0x440ac0, max_reg_num=0x46b780,
    can_reverse_comparison_p=0x4fe260, get_attr_type=0x4bc370, start_sequence=0x46e420, end_sequence=0x46e530,
    emit_move_insn=0x47bee0, delete_insn=0x4fed20, emit_insn_after_with_line_notes=0x46ddd0, reg_scan_update=0x524140,
    build=0x555ef0, size_int=0x492530, sub_optab=0x5d1e94, xor_optab=0x5ccaf0, ior_optab=0x5c76e4, abs_optab=0x5d1e8c,
    neg_optab=0x5cca98, flag_expensive_optimizations=0x5c43e4, swap_condition=0x4fe3c0, mode_class=0x5a7704,
    mode_size=0x5a7794, const1=0x5d29ec, get_last_insn=0x46d4e0, expand_unop=0x5109e0, expand_binop=0x50db60,
    expand_shift=0x475370, delete_insns_since=0x46dab0, convert_move=0x479510, count_reg_references=0x4916d0,
    emit_store_flag_rest=0x4787b7, ret_exp=0x4fc441, ret_flag_ok=0x4fc6e4, ret_flag_no=0x4fc939, ret_truthop=0x499e5a,
    ret_truthop_done=0x49a8b6, ready_cost_rest=0x4b7705,
)
# where a jump to the added code goes, and the instructions it replaces
HOOKS = {
    "hook_exp": (0x4FC43C, "a1e8745c00"),
    "hook_flag": (0x4FC67B, "8b55f066833a31"),
    "hook_truthop": (0x499E54, "8b46108b5f10"),
    "hook_cost": (0x4B7700, "568b742408"),
    "hook_store_flag": (0x4787B0, "83ec088b44240c"),
}
REFS_CALL = 0x491580  # recompute_reg_usage's call of count_reg_references (PATTERN (insn))
MODE_CLASS = 0x5A7704
# operands that read mode_class to see whether an FP register may hold a mode (HARD_REGNO_MODE_OK, inlined 49 times)
FP_SITES = [
    0x40a556, 0x430db1, 0x430ded, 0x4311b9, 0x4330a8, 0x46ba37, 0x46ba66, 0x46c7cd, 0x46c7f6, 0x478ff6, 0x479e77,
    0x4864c8, 0x48658f, 0x486ca7, 0x486cea, 0x4a87de, 0x4a89df, 0x4a91d8, 0x4a9a45, 0x50357d, 0x521b4a, 0x521c61,
    0x521ff1, 0x5290df, 0x52b87b, 0x52ba41, 0x52bd05, 0x52be97, 0x52c11b, 0x52cb4b, 0x52cba5, 0x52d615, 0x52e101,
    0x53474e, 0x5347e5, 0x534a4a, 0x534b81, 0x535172, 0x535338, 0x535359, 0x538f4d, 0x5395d4, 0x53a877, 0x53ab78,
    0x53abc7, 0x53acb7, 0x53bfae, 0x54c812, 0x55c48a,
]


def rebuild():
    """Compile the C source; write the machine code and the addresses of the hooks to code.txt."""
    with tempfile.TemporaryDirectory() as td:
        def run(*args):
            return subprocess.run([str(a) for a in args], check=True, cwd=td, capture_output=True, text=True).stdout

        run("gcc", "-m32", "-Os", "-march=i486", "-ffreestanding", "-fno-pic", "-fno-asynchronous-unwind-tables",
            "-fno-stack-protector", "-fcf-protection=none", "-mpreferred-stack-boundary=2", "-fomit-frame-pointer",
            "-fno-toplevel-reorder", "-Wall", "-Werror", "-c", HERE / "libmcc.c", "-o", "c.o")
        run("gcc", "-m32", "-c", HERE / "hooks.s", "-o", "h.o")
        run("ld", "-m", "elf_i386", "-Ttext", hex(ADDR), "-e", "hook_exp",
            *[f"--defsym={k}={v:#x}" for k, v in SYMBOLS.items()], "h.o", "c.o", "-o", "x.elf")
        if any(s in run("objdump", "-h", "x.elf") for s in (".data", ".bss", ".rodata")):
            sys.exit("the added code must not have data sections")
        run("objcopy", "-O", "binary", "-j", ".text", "x.elf", "x.bin")
        at = {l.split()[2]: l.split()[0] for l in run("nm", "x.elf").splitlines()}
        code = (Path(td) / "x.bin").read_bytes().hex()
    names = [*HOOKS, "hook_refs", "fp_mode_class"]
    CODE.write_text("".join(f"{n} {at[n]}\n" for n in names) + "\n"
                    + "\n".join(code[i:i + 96] for i in range(0, len(code), 96)) + "\n")


def patched(cc1):
    head, _, body = CODE.read_text().partition("\n\n")
    at = {n: int(a, 16) for n, a in (l.split() for l in head.splitlines())}
    code = bytes.fromhex(body)
    d = bytearray(cc1)

    def jump(op, place, target):
        return op + struct.pack("<i", target - (place + 5))

    # a new section for the code
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    count, opt = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
    section_align, file_align = struct.unpack_from("<2I", d, pe + 24 + 32)
    image = struct.unpack_from("<I", d, pe + 24 + 56)[0]
    entry = pe + 24 + opt + 40 * count
    assert image == ADDR - BASE and not any(d[entry:entry + 40])
    d += bytes(-len(d) % file_align)
    raw = code + bytes(-len(code) % file_align)
    d[entry:entry + 40] = struct.pack("<8s6I2HI", b".libm", len(code), image, len(raw), len(d), 0, 0, 0, 0, 0x60000020)
    struct.pack_into("<H", d, pe + 6, count + 1)
    struct.pack_into("<I", d, pe + 24 + 56, image + -(-len(code) // section_align) * section_align)
    d += raw
    # file offsets equal addresses minus BASE in every section of this program
    for name, (place, old) in HOOKS.items():
        old = bytes.fromhex(old)
        assert d[place - BASE:place - BASE + len(old)] == old, name
        d[place - BASE:place - BASE + len(old)] = jump(b"\xe9", place, at[name]) + b"\x90" * (len(old) - 5)
    assert d[REFS_CALL - BASE:REFS_CALL - BASE + 5] == jump(b"\xe8", REFS_CALL, SYMBOLS["count_reg_references"])
    d[REFS_CALL - BASE:REFS_CALL - BASE + 5] = jump(b"\xe8", REFS_CALL, at["hook_refs"])
    for place in FP_SITES:
        assert struct.unpack_from("<I", d, place - BASE)[0] == MODE_CLASS
        struct.pack_into("<I", d, place - BASE, at["fp_mode_class"])
    return bytes(d)


def install(out):
    """Write the compiler's folder. Files that are already right keep their time stamp (ninja's restat), and each
    one is replaced in a single step: several checkouts share build/compilers and may build at the same time."""
    src = out.parent.parent / "3.8.1"
    cc1 = (src / "cc1.exe").read_bytes()
    sha1 = hashlib.sha1(cc1).hexdigest()
    if sha1 != CC1_SHA1:
        sys.exit(f"{src / 'cc1.exe'} is not the program this was written for (sha1 {sha1}, expected {CC1_SHA1})")
    out.parent.mkdir(parents=True, exist_ok=True)
    files = {p.name: p.read_bytes() for p in src.iterdir() if p.is_file()}
    files["cc1.exe"] = patched(cc1)
    for name, data in sorted(files.items(), key=lambda f: f[0] == out.name):  # cc1.exe last
        dst = out.parent / name
        if dst.exists() and dst.read_bytes() == data:
            continue
        fd, tmp = tempfile.mkstemp(dir=out.parent)
        with os.fdopen(fd, "wb") as f:
            f.write(data)
        shutil.copymode(src / name, tmp)
        os.replace(tmp, dst)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    rebuild() if sys.argv[1] == "--rebuild" else install(Path(sys.argv[1]))
