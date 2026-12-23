#include "game.h"

s32 fn_8000583C(s32, f32, f32, f32, f32, f32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);

void fn_80147EF4(void *arg0) {
    f32 temp_f4;
    u8 temp_r28;
    void *temp_r3;

    temp_r28 = (*(u8 *)((u8 *)arg0 + 0x91));
    if ((s32) temp_r28 == 0) {
        temp_r3 = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0xFF, 0.0f, -190.0f, -3900.0f, 18096.0f, 0x01000202, 0);
        (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
        if (temp_r3 != NULL) {
            temp_f4 = (*(f32 *)((u8 *)temp_r3 + 0x188));
            (*(s32 *)((u8 *)temp_r3 + 0x780)) = fn_8000583C(0, (*(f32 *)((u8 *)temp_r3 + 0x18C)), 1000.0f, 1000.0f, temp_f4 + 500.0f, temp_f4 - 500.0f);
            (*(f32 *)((u8 *)temp_r3 + 0xA4)) = (f32) (*(f32 *)((u8 *)temp_r3 + 0x188));
        }
        (*(s32 *)((u8 *)arg0 + 0xDC)) = fn_800F47C8(-1, 7, 0xCC, 0, 0xFF, 0.0f, 2489.0f, -3903.0f, 14380.0f, 0x01000202, 0);
        (*(s32 *)((u8 *)arg0 + 0xE4)) = fn_800F47C8(-1, 7, 0xE5, 0, 0xFF, 0.0f, 2550.0f, -3900.0f, 14540.0f, 0x01000202, 0);
        temp_r3 = fn_800F47C8(-1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 0.0f, -4220.0f, 18173.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0xE0)) = temp_r3;
        if (temp_r3 != NULL) {
            (*(f32 *)((u8 *)temp_r3 + 0xA4)) = (f32) 100.0f;
            (*(f32 *)((u8 *)temp_r3 + 0xA8)) = (f32) 90.0f;
        }
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r28;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) 0.0f;
    }
}
