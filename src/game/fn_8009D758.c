#include "game.h"

void fn_8009E544(s32);
void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
extern u8 lbl_8021CE94[];

void fn_8009D758(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13_2;
    u16 temp_r0;
    u8 temp_r10;

    temp_r0 = lbl_803381B0->value52430;
    temp_f10 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r10 == 0) {
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x20)) {
            temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f10 * 1.8f);
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13_2;
            if (temp_f13_2 < -20.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -20.0f;
            }
            temp_f11 = (*(f32 *)((u8 *)arg0 + 0x7EC));
            temp_f0 = (temp_f11 * temp_f10) + (*(f32 *)((u8 *)arg0 + 0x64));
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0;
            temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + (*(f32 *)((u8 *)arg0 + 0x9E0));
            if ((temp_f0 <= temp_f12)) {
                temp_f0_2 = temp_f11 * -0.5f;
                (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f12;
                (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
                (*(s32 *)((u8 *)arg0 + 0x7E8)) = (s32) temp_r10;
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f0_2;
                if (temp_f0_2 < 1.8f) {
                    (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
                }
                (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r10;
            } else {
                (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000000;
            }
        }
        ((void (**)(void *))lbl_8021CE94)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r10 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        if ((s32) (*(s32 *)((u8 *)arg0 + 0x1060)) != 0) {
            fn_8009E544(arg0);
        }
        fn_800A402C(arg0);
    }
}
