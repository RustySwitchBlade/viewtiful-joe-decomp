/* The Dolphin SDK's MTX library, psmtx.c: paired-single matrix helpers. The game's binary
   contains one: it rewrites a 3x4 matrix column by column, the order the array routines
   take. Assembly in the original, generated here from its listing. */
#include <dolphin/mtx/mtx.h>

asm void PSMTXReorder(const register Mtx src, register f32* dest) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    ps_merge00 f6, f0, f2
    psq_l f3, 0x18(r3), 0, 0
    ps_merge01 f12, f4, f0
    psq_l f5, 0x28(r3), 0, 0
    ps_merge11 f7, f2, f4
    psq_st f6, 0x0(r4), 0, 0
    ps_merge00 f8, f1, f3
    psq_st f12, 0x8(r4), 0, 0
    ps_merge01 f9, f5, f1
    psq_st f7, 0x10(r4), 0, 0
    ps_merge11 f10, f3, f5
    psq_st f8, 0x18(r4), 0, 0
    psq_st f9, 0x20(r4), 0, 0
    psq_st f10, 0x28(r4), 0, 0
    blr
}
