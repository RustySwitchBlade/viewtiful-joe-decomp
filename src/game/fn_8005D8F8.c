#include "game.h"

f32 cosf(f32);

void fn_8005D8F8(void *arg0) {
    f32 temp_f0;
    f32 temp_f29;
    f32 var_f0;
    f32 var_f13;
    register u8 temp_r0 asm("r0");
    register u8 temp_r0_2 asm("r0");
    u8 temp_r9;
    u8 temp_r9_2;

    temp_f29 = lbl_803381B0->value52484;
    if (((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) == 0) && ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x2000) && ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) && ((*(f32 *)((u8 *)arg0 + 0xB0)) <= 60.0f)) {
        temp_r9 = (*(u8 *)((u8 *)arg0 + 0x275));
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
        if (temp_r9 > 0x3CU) {
            temp_r0 = temp_r9 - 6;
            (*(u8 *)((u8 *)arg0 + 0x275)) = temp_r0;
            if (temp_r0 <= 0x3BU) {
                (*(u8 *)((u8 *)arg0 + 0x275)) = 0x3CU;
            }
        }
        temp_r9_2 = (*(u8 *)((u8 *)arg0 + 0x276));
        if (temp_r9_2 > 0x3CU) {
            temp_r0_2 = temp_r9_2 - 6;
            (*(u8 *)((u8 *)arg0 + 0x276)) = temp_r0_2;
            if (temp_r0_2 <= 0x3BU) {
                (*(u8 *)((u8 *)arg0 + 0x276)) = 0x3CU;
            }
        }
        var_f0 = (temp_f29 * 0.6f) + (*(f32 *)((u8 *)arg0 + 0xAC));
        (*(f32 *)((u8 *)arg0 + 0xAC)) = var_f0;
        if ((var_f0 >= 3.1415927f)) {
            do {
                var_f0 -= 6.2831855f;
            } while ((var_f0 >= 3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0xAC)) = var_f0;
        }
        var_f13 = (*(f32 *)((u8 *)arg0 + 0xAC));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0xAC)) = temp_f0;
        }
        (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) ((cosf((*(f32 *)((u8 *)arg0 + 0xAC))) * 0.65f * temp_f29) + 1.0f);
        (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) ((cosf((*(f32 *)((u8 *)arg0 + 0xAC))) * 0.7f * temp_f29) + 1.0f);
        (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) ((cosf((*(f32 *)((u8 *)arg0 + 0xAC))) * 0.65f * temp_f29) + 1.0f);
    }
}
