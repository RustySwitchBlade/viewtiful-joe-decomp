#include "game.h"

void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_80338160;

void fn_80099C78(void *arg0) {
    f32 temp_f0;
    s32 *temp_r9;
    s32 *temp_r9_2;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
        if (temp_r9 != NULL) {
            *temp_r9 &= 0xFBFFFFFF;
        }
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
            temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338160;
            (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
            if (temp_f0 > 900.0f) {
                temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0x304));
                if (temp_r9_2 != NULL) {
                    *temp_r9_2 |= 0x04000000;
                }
                fn_800FE8C0(arg0, 1, 3);
            }
        }
        return;
    }
}
