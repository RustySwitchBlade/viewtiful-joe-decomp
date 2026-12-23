#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800BFDCC(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f31;
    s16 temp_r0_2;
    register s16 temp_r9_2 asm("r9");
    s32 temp_r0;
    s32 var_r0;
    register u8 temp_r9 asm("r9");

    temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7EC));
    temp_f31 = lbl_803381B0->value52484;
    temp_f0_2 = (temp_f0 * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64));
    temp_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF7FFF;
    (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (temp_f0 + 0.2f);
    (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0_2;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = temp_r0;
    if ((temp_f0_2 >= 1000.0f)) {
        temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) - 0x10;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((temp_r0 & 0xFFFFF8FF) | 0x10);
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
        if (temp_r9 <= 0x10U) {
            fn_800FE8C0(arg0, 1, 4);
        }
    }
    temp_f0_3 = (*(f32 *)((u8 *)arg0 + 0xB0)) + temp_f31;
    (*(f32 *)((u8 *)arg0 + 0xB0)) = temp_f0_3;
    if ((temp_f0_3 >= 1.0f)) {
        temp_r9_2 = (*(u16 *)((u8 *)arg0 + 0xA2)) + 1;
        (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) temp_r9_2;
        if (temp_r9_2 > 2) {
            (*(u16 *)((u8 *)arg0 + 0xA2)) = 0U;
        }
        temp_r0_2 = (s16) (*(u16 *)((u8 *)arg0 + 0xA2));
        if (temp_r0_2 == 1) {
            var_r0 = (((*(s32 *)((u8 *)arg0 + 0x17C)) & 0xBFFFFFFF) | 0x20000000) & 0xEFFFFFFF;
        } else if (temp_r0_2 == 2) {
            var_r0 = ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x9FFFFFFF) | 0x10000000;
        } else {
            var_r0 = ((*(s32 *)((u8 *)arg0 + 0x17C)) | 0x40000000) & 0xCFFFFFFF;
        }
        (*(s32 *)((u8 *)arg0 + 0x17C)) = var_r0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 0.0f;
    }
}
