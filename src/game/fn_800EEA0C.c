#include "game.h"

void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_80202588[];
extern f32 lbl_8020258C[];

void fn_800EEA0C(void *arg0) {
    s32 *temp_r11;
    s32 *temp_r9;
    void *temp_r3;

    temp_r3 = fn_800F47C8(-1, 0x40003, 0xB6, 0, 0xFF, 0x01000202, 0, lbl_8020258C[0], (*(f32 *)((u8 *)arg0 + 0x60)), (*(f32 *)((u8 *)arg0 + 0x64)) - lbl_80202588[0], (*(f32 *)((u8 *)arg0 + 0x68)));
    (*(s32 *)((u8 *)arg0 + 0x808)) = temp_r3;
    temp_r11 = (*(s32 *)((u8 *)arg0 + 0x304));
    *temp_r11 |= 0x04000000;
    temp_r9 = (*(s32 *)((u8 *)temp_r3 + 0x304));
    *temp_r9 &= 0xFBFFFFFF;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
