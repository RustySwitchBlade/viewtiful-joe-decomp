#include "game.h"

void fn_8019C7CC(s32);

void fn_800F3A2C(void *arg0) {
    s32 temp_r0;
    u16 temp_r9;
    u32 *temp_r10;
    u32 temp_r9_2;

    temp_r9 = (*(u16 *)((u8 *)arg0 + 0xA0));
    temp_r0 = (s16) temp_r9 >> 5;
    temp_r10 = &lbl_803381B0->flagsAA8;
    temp_r9_2 = temp_r10[temp_r0];
    temp_r10[temp_r0] = temp_r9_2 & ~(0x80000000U >> (temp_r9 & 0x1F));
    fn_8019C7CC(arg0);
}
