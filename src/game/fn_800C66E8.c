#include "game.h"

void PSVECAdd(s32, s32, s32);
s32 fn_800C4C4C(s32);
s32 fn_8019D630(void);

void fn_800C66E8(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s32 temp_r30;
    s32 temp_r3;
    void *temp_r29;

    temp_r3 = arg0 + 0x40;
    temp_r30 = arg0 + 0x58;
    PSVECAdd(temp_r3, temp_r30, temp_r3);
    temp_r29 = arg0 + 0x114;
    PSVECAdd(temp_r30, arg0 + 0x64, temp_r30);
    (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)arg0 + 0x9C)));
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * (*(f32 *)((u8 *)arg0 + 0xC4)));
    temp_f0 = (*(f32 *)((u8 *)temp_r29 + 0x10)) + 1.0f;
    (*(f32 *)((u8 *)temp_r29 + 0x10)) = temp_f0;
    if ((temp_f0 >= 20.0f)) {
        temp_f0_2 = (f32) (f64) (fn_8019D630() & 1) * 0.5f;
        (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x5C)) = temp_f0_2;
        (*(f32 *)((u8 *)arg0 + 0xC4)) = (f32) 0.9f;
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x6C)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0xA4)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA4)) + 1);
    }
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
