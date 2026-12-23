#include "game.h"

s32 *fn_8000583C(s32, f32, f32, f32, f32, f32);
void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8019CF9C(s32);

void fn_8015C890(void *arg0) {
    f32 temp_f4;
    s32 *temp_r11;
    u8 temp_r25;
    void *temp_r3;

    temp_r25 = (*(u8 *)((u8 *)arg0 + 0x91));
    if ((s32) temp_r25 == 0) {
        temp_r3 = fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, 0x01000202, 0, 0.0f, 100.0f, 955.0f, 9790.0f);
        (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
        temp_f4 = (*(f32 *)((u8 *)temp_r3 + 0x188));
        (*(s32 *)((u8 *)temp_r3 + 0x780)) = fn_8000583C(0, (*(f32 *)((u8 *)temp_r3 + 0x18C)), 1000.0f, 1000.0f, temp_f4 + 500.0f, temp_f4 - 500.0f);
        (*(f32 *)((u8 *)temp_r3 + 0xA4)) = (f32) (*(f32 *)((u8 *)temp_r3 + 0x188));
        fn_800F47C8(-1, 0x40007, 0x94, 0, 0xFF, 0x01000202, 0, 0.0f, 100.0f, 955.0f, 9790.0f);
        if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0) {
            temp_r11 = (*(s32 *)((u8 *)temp_r3 + 0x780));
            (*(f32 *)((u8 *)temp_r3 + 0x188)) = (f32) ((*(f32 *)((u8 *)temp_r3 + 0x188)) + 450.0f);
            *temp_r11 &= 0xFFFFFFFD;
        }
        (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r25;
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
    }
    if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0) {
        fn_8019CF9C(arg0);
    }
}
