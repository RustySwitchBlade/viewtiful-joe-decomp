#include "game.h"

void fn_80122DF8(void *arg0, s32 arg1, s32 arg2) {
    register s16 temp_r5 asm("r5");
    s16 temp_r5_2;
    register s16 var_r0 asm("r0");
    register s32 temp_r4 asm("r4");

    temp_r5 = arg2 << 8;
    (*(u16 *)((u8 *)arg0 + 0x22)) = temp_r5;
    temp_r5_2 = temp_r5 - (*(u16 *)((u8 *)arg0 + 0x16));
    temp_r4 = temp_r5_2 / arg1;
    (*(u16 *)((u8 *)arg0 + 0x20)) = (s16) temp_r4;
    if ((s16) temp_r4 == 0) {
        var_r0 = -1;
        if (temp_r5_2 > 0) {
            var_r0 = 1;
        }
        (*(u16 *)((u8 *)arg0 + 0x20)) = var_r0;
    }
    (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) | 0x100);
}
