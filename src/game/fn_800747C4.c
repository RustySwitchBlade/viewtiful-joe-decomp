#include "game.h"

s32 fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_80129D10(s32, s32);

void fn_800747C4(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f12;
    s32 *temp_r11;
    s32 *temp_r9;
    u8 temp_r0;
    u8 temp_r0_2;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x93));
    switch ((s32) temp_r0) {
    case 0:
        temp_r11 = (*(s32 *)((u8 *)arg0 + 0x304));
        (*(f32 *)((u8 *)arg0 + 0x26C)) = (f32) 6.0f;
        if (temp_r11 != NULL) {
            *temp_r11 &= 0xFBFFFFFF;
        }
        temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x95));
        if (((s32) temp_r0_2 != 2) && ((s32) temp_r0_2 != 6)) {
            (*(s32 *)((u8 *)arg0 + 0x1060)) = fn_800F47C8(-1, 0x840003, 0x74, 0, 0xFF, 0x202, 0, (*(f32 *)((u8 *)arg0 + 0xA4)) + -1.5707964f, 0.0f, (*(f32 *)((u8 *)arg0 + 0x188)), (*(f32 *)((u8 *)arg0 + 0x18C)) + 20.0f);
        }
        (*(u8 *)((u8 *)arg0 + 0x93)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x93)) + 1);
        return;
    case 1:
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x26C)) - 0.01f;
        (*(f32 *)((u8 *)arg0 + 0x26C)) = temp_f12;
        temp_f11 = (*(f32 *)((u8 *)arg0 + 0xA4));
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) - ((temp_f12 * 3.1415927f) / 180.0f);
        (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
        if (temp_f0 < temp_f11) {
            (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f11;
            if ((s32) lbl_803381B0->modeC8C == 0) {
                fn_80129D10(1, 3);
            }
            if ((s32) lbl_803381B0->modeC8C == 1) {
                fn_80129D10(1, 0xB);
            }
            temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
            (*(u16 *)((u8 *)arg0 + 0x9C)) = 0;
            if (temp_r9 != NULL) {
                *temp_r9 |= 0x04000000;
            }
            (*(u8 *)((u8 *)arg0 + 0x92)) = 7;
        }
        return;
    }
}
