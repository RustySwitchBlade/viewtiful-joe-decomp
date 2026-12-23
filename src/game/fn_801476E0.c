#include "game.h"

s32 *fn_8000583C(s32, f32, f32, f32, f32, f32);
void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_801476E0(void *arg0) {
    f32 temp_f13;
    f32 temp_f4;
    s32 *temp_r3_2;
    u8 temp_r29;
    void *temp_r3;

    temp_r29 = (*(u8 *)((u8 *)arg0 + 0x91));
    if ((s32) temp_r29 == 0) {
        temp_r3 = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0xFF, 0x01000202, 0, 0.0f, -190.0f, -5200.0f, 20091.0f);
        (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
        temp_f4 = (*(f32 *)((u8 *)temp_r3 + 0x188));
        temp_r3_2 = fn_8000583C(0, (*(f32 *)((u8 *)temp_r3 + 0x18C)), 1000.0f, 1000.0f, temp_f4 + 500.0f, temp_f4 - 500.0f);
        temp_f13 = (*(f32 *)((u8 *)temp_r3 + 0x188));
        (*(s32 *)((u8 *)temp_r3 + 0x780)) = temp_r3_2;
        (*(f32 *)((u8 *)temp_r3 + 0xA4)) = temp_f13;
        (*(f32 *)((u8 *)temp_r3 + 0x188)) = (f32) (temp_f13 + 450.0f);
        *temp_r3_2 &= 0xFFFFFFFD;
        (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r29;
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
    }
}
