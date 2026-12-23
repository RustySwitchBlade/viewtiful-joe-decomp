#include "game.h"

void fn_8019C5C0(s32);
extern u8 lbl_8021BD30[];

void fn_8008ADC4(void *arg0) {
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f13_2;
    f32 var_f11;
    s32 temp_r0;
    u8 temp_r11;

    var_f11 = 0.0f;
    temp_r0 = (*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x20;
    temp_f10 = lbl_803381B0->value52484;
    if (temp_r0 == 0) {
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f10 * 1.8f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13_2;
        if (temp_f13_2 < -20.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -20.0f;
        }
        temp_r11 = (*(u8 *)((u8 *)arg0 + 0x94));
        temp_f12 = ((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f10) + (*(f32 *)((u8 *)arg0 + 0x64));
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
        if ((s32) temp_r11 == 0x75) {
            var_f11 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 50.0f;
        }
        if ((s32) temp_r11 == 0x9E) {
            var_f11 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 50.0f;
        }
        if ((s32) temp_r11 == 0x90) {
            var_f11 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 50.0f;
        }
        if ((temp_f12 <= var_f11)) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = var_f11;
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            __asm__ volatile("" ::: "memory");
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r0;
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x260)) = var_f11;
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = (s32) temp_r0;
        }
    }
    ((void (**)(void *))lbl_8021BD30)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C5C0(arg0);
    }
}
