#include "game.h"

extern void (*lbl_8021BD70[])(void *);

void fn_8008CF78(void *arg0) {
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;

    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x2E0));
    temp_f11 = lbl_803381B0->value52484;
    if ((*(f32 *)((u8 *)arg0 + 0x64)) > temp_f13) {
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f13;
    }
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f11 * 1.8f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13_2;
        if (temp_f13_2 < -14.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -14.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f11) + (*(f32 *)((u8 *)arg0 + 0x64)));
    }
    temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 35.0f;
    if ((*(f32 *)((u8 *)arg0 + 0x64)) < temp_f12) {
        s32 zero = 0;
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
        (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = zero;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f12;
        (*(s32 *)((u8 *)arg0 + 0x7E8)) = zero;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF7FFF);
    (*(u8 *)((u8 *)arg0 + 0x7D1)) = 1;
    (*(u8 *)((u8 *)arg0 + 0x7D2)) = 1;
    lbl_8021BD70[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
}
