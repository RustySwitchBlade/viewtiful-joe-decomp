#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern f32 lbl_801FDCD0[];
extern u8 lbl_8021BD4C[];
extern u8 lbl_8021BD8C[];

void fn_8008C3EC(void *arg0) {
    s32 temp_r0_2;
    u16 temp_r0;
    u8 temp_r11;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r11 == 0) {
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021BD4C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r11;
        }
        (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) lbl_801FDCD0[0];
    } else if ((s32) temp_r11 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_2 = (*(s32 *)((u8 *)arg0 + 0x7A8));
    if (temp_r0_2 < 0) {
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_2 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021BD8C);
    }
    fn_800DD4C4(arg0);
}
