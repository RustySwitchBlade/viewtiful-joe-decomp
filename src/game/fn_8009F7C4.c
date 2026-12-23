#include "game.h"

void *fn_8009F844(s32);

s32 fn_8009F7C4(u32 arg0) {
    s32 var_r3;
    void *temp_r3;
    register u8 *bitset asm("r9");
    register u32 word_offset asm("r8");

    temp_r3 = fn_8009F844(arg0);
    if (temp_r3 != NULL) {
        if (((s32) (*(u8 *)((u8 *)temp_r3 + 0x90)) == 3) || ((s16) (*(s16 *)((u8 *)temp_r3 + 0xFAC)) <= 0)) {
            return 1;
        }
        goto block_5;
    }
    bitset = (u8 *)lbl_803381B0 + 0xAC8;
    word_offset = (arg0 >> 3U) & 0x1FFFFFFC;
    var_r3 = 1;
    if (!(*(s32 *)(bitset + word_offset) & (0x80000000U >> (arg0 & 0x1F)))) {
block_5:
        var_r3 = 0;
    }
    return var_r3;
}
