#include "game.h"

void fn_80044E8C(s32);
s32 fn_800A214C(s32, s32);
void fn_800A2260(s32);
extern f32 lbl_801F97E8[];
extern f32 lbl_801F97EC[];
extern u8 lbl_80216B5C[];

void fn_80041E0C(void *arg0) {
    f32 temp_f31;
    f32 var_f0;

    temp_f31 = lbl_803381B0->value52484;
    if (fn_800A214C(arg0, 0x14) <= 0) {
        fn_80044E8C(arg0);
    }
    if ((s16) (*(s16 *)((u8 *)arg0 + 0x1050)) > 0) {
        fn_800A2260(arg0);
    }
    if (((u8) (*(u8 *)((u8 *)arg0 + 0x95)) > 1U) && ((u8) (*(s8 *)((u8 *)arg0 + 0x91)) <= 1U) && (lbl_803381B0->flagsAA4 & 0x40000000)) {
        var_f0 = (temp_f31 * lbl_801F97E8[0]) + (*(f32 *)((u8 *)arg0 + 0x7EC));
    } else {
        var_f0 = temp_f31 * lbl_801F97EC[0];
    }
    (*(f32 *)((u8 *)arg0 + 0x7EC)) = var_f0;
    __asm__ volatile("" ::: "memory");
    ((void (**)(void *))lbl_80216B5C)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
}
