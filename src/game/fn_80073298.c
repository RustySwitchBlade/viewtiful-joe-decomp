#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern u8 lbl_80219988[];
extern u8 lbl_80219A30[];
extern u8 lbl_80219A68[];

void fn_80073298(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13_2;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    temp_f11 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f11 * 1.8f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13_2;
        if (temp_f13_2 < -20.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -20.0f;
        }
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4));
        temp_f0 = ((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f11) + (*(f32 *)((u8 *)arg0 + 0x64));
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0;
        if ((temp_f0 <= temp_f12)) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
            (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r0_2;
            __asm__ volatile("" ::: "memory");
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f12;
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = (s32) temp_r0_2;
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
        } else {
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000000;
        }
        ((void (**)(void *))lbl_80219A68)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 1U) {
        fn_800DD9A0(arg0, lbl_80219988);
    }
    if (((*(f32 *)((u8 *)arg0 + 0x64)) - (*(f32 *)((u8 *)arg0 + 0x260))) < 0.0f) {
        fn_800DD9A0(arg0, lbl_80219A30);
    }
    fn_800DD4C4(arg0);
}
