#include "game.h"

void *fn_800F4578(s32, s32, s32);
s32 fn_80117E48(s32);
extern u8 lbl_80225CB0[];

void *fn_800F4758(void *arg0) {
    void *temp_r3;

    temp_r3 = fn_800F4578(arg0, fn_80117E48((*(s16 *)((u8 *)arg0 + 0xA))), (u8 *)lbl_803381B0 + 0xCA4);
    if (temp_r3 != NULL) {
        ((void (**)(void *))lbl_80225CB0)[(*(u8 *)((u8 *)temp_r3 + 0x9A))](temp_r3);
    }
    return temp_r3;
}
