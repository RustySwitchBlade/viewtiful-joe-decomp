#include "game.h"

f32 sinf(f32);

void fn_8008C908(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f31;
    f32 var_f13;
    f32 var_f13_2;
    s32 temp_r0;
    temp_f31 = lbl_803381B0->value52484;
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x8000);
    if ((*(u8 *)((u8 *)arg0 + 0x92)) == 0) {
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
    temp_f0 = (*(f32 *)((u8 *)arg0 + 0x9D4)) - temp_f31;
    (*(f32 *)((u8 *)arg0 + 0x9D4)) = temp_f0;
    (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (temp_f31 * 1.8f);
    if ((temp_f0 < 0.0f) || ((*(s32 *)((u8 *)arg0 + 0x174)) & 2)) {
        (*(u8 *)((u8 *)arg0 + 0x7D1)) = 1;
    }
    temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2F4)) + 10.0f;
    if ((temp_f12 <= (*(f32 *)((u8 *)arg0 + 0x64))) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7D0)) != 0)) {
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
    }
    temp_f12_2 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 35.0f;
    if (((*(f32 *)((u8 *)arg0 + 0x64)) <= temp_f12_2)) {
        temp_r0 = (*(s32 *)((u8 *)arg0 + 0x174)) & 0x40;
        if (temp_r0 != 0) {
            var_f13 = (*(f32 *)((u8 *)arg0 + 0x7AC)) + 0.04f;
            (*(f32 *)((u8 *)arg0 + 0x7AC)) = var_f13;
            if ((var_f13 >= 3.1415927f)) {
                do {
                    var_f13 -= 6.2831855f;
                } while ((var_f13 >= 3.1415927f));
                (*(f32 *)((u8 *)arg0 + 0x7AC)) = var_f13;
            }
            var_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7AC));
            if ((var_f13_2 <= -3.1415927f)) {
                do {
                    temp_f0_2 = var_f13_2 + 6.2831855f;
                    var_f13_2 = temp_f0_2;
                } while ((temp_f0_2 <= -3.1415927f));
                (*(f32 *)((u8 *)arg0 + 0x7AC)) = temp_f0_2;
            }
            (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((sinf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 0.2f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
            (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((sinf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 0.5f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x68)));
            return;
        }
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r0;
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12_2;
        (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f12_2;
        __asm__ volatile("" ::: "memory");
        (*(s32 *)((u8 *)arg0 + 0x7E8)) = (s32) temp_r0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x7E7)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000100;
}
