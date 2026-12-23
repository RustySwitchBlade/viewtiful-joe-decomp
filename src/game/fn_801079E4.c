#include "game.h"

void fn_801079E4(void *arg0) {
    u32 temp_r0;

    if (((*(s32 *)((u8 *)lbl_803381B0 + 0xF4)) & 0x400) && (temp_r0 = lbl_803381B0->flagsAA4, (((temp_r0 & 0x40000000) == 0) == 0))) {
        if (temp_r0 & 0x01000000) {
            (*(u8 *)((u8 *)arg0 + 0x28FA)) = 1;
        }
        if (lbl_803381B0->flagsAA4 & 0x400000) {
            (*(u8 *)((u8 *)arg0 + 0x28FA)) = 0;
        }
    }
}
