#include "game.h"

extern u8 lbl_802EACE4[];

void fn_80124320(s32 arg0, s32 arg1) {
    s32 temp_r11;
    void *temp_r3;

    temp_r3 = (arg0 * 0x14C) + lbl_802EACE4;
    temp_r11 = arg1 + 0x8000;
    (*(s32 *)((u8 *)temp_r3 + 0x74)) = (s32) (arg1 * 2);
    (*(s32 *)((u8 *)temp_r3 + 0x6C)) = arg1;
    (*(s32 *)((u8 *)temp_r3 + 0x70)) = temp_r11;
    (*(s32 *)((u8 *)temp_r3 + 0x78)) = (s32) (temp_r11 * 2);
}
