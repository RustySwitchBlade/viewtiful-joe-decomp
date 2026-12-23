#include "game.h"

void fn_80005378(s32, s32, f32);
s32 fn_800A3F44(s32, s32);
s32 fn_80129D10(s32, s32);

void fn_8007B8B4(void *arg0) {
    f32 temp_f0;
    f32 temp_f9;
    s16 var_r9;
    u8 temp_r0;
    register u8 temp_r0_2 asm("r0");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f9 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r0;
        fn_800A3F44(arg0, 1);
        fn_80129D10(1, 6);
        fn_80005378(2, 3, 20.0f);
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 10.0f;
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0xFFU;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        (*(f32 *)((u8 *)arg0 + 0x6C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x6C)) - (temp_f9 * 0.34906587f));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) - (temp_f9 * 10.0f));
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f9 * 0.9f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f0;
        if (temp_f0 < -22.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -22.0f;
        }
        var_r9 = (s16) (temp_f9 * 10.0f);
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f9) + (*(f32 *)((u8 *)arg0 + 0x64)));
        if (var_r9 <= 0) {
            var_r9 = 1;
        }
        temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x277)) - var_r9;
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r0_2;
        if (temp_r0_2 <= 0xAU) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        }
        return;
    }
}
