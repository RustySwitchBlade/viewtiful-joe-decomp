#include "game.h"

void fn_800FE8C0(s32, s32, s32);
f32 sinf(f32);

void fn_8008D074(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f13;
    f32 var_f13_2;
    u8 temp_r0;
    u8 var_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        if ((*(f32 *)((u8 *)arg0 + 0x828)) > (*(f32 *)((u8 *)arg0 + 0x68))) {
            var_r0 = 2;
            var_f0 = -18.0f;
        } else {
            var_r0 = 1;
            var_f0 = 18.0f;
        }
        (*(u8 *)((u8 *)arg0 + 0x92)) = var_r0;
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0;
        break;
    case 1:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7B4));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) + temp_f13);
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) {
            var_f0_2 = temp_f13 - (temp_f31 * 0.5f);
        } else {
            var_f0_2 = temp_f13 - temp_f31;
        }
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0_2;
        __asm__ volatile("" ::: "memory");
        if (((*(f32 *)((u8 *)arg0 + 0x7B4)) <= 0.0f)) {
            (*(f32 *)((u8 *)arg0 + 0x7B4)) = (f32) 0.0f;
            fn_800FE8C0(arg0, 1, 0);
        }
        break;
    case 2:
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7B4));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) + temp_f13_2);
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) {
            var_f0_3 = (temp_f31 * 0.5f) + temp_f13_2;
        } else {
            var_f0_3 = temp_f13_2 + temp_f31;
        }
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0_3;
        __asm__ volatile("" ::: "memory");
        if (((*(f32 *)((u8 *)arg0 + 0x7B4)) >= 0.0f)) {
            (*(f32 *)((u8 *)arg0 + 0x7B4)) = (f32) 0.0f;
            fn_800FE8C0(arg0, 1, 0);
        }
        break;
    }
    if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) {
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (temp_f31 * 0.45f);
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
                temp_f0 = var_f13_2 + 6.2831855f;
                var_f13_2 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x7AC)) = temp_f0;
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((sinf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 0.2f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((sinf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 0.5f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x68)));
    }
}
