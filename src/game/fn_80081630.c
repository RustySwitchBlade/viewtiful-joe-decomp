#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A3E60(s32, s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern f32 lbl_801FD308[];
extern u8 lbl_8021AE70[];
extern u8 lbl_8021AF50[];
extern f32 lbl_8033812C;

void fn_80081630(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    lbl_8033812C = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021AF50)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    temp_f31 = lbl_801FD308[0];
    temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) - lbl_8033812C;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
    if (temp_f0 < temp_f31) {
        fn_800A3E60(arg0, lbl_8021AE70, 4);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f31;
    }
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        fn_800A3EB0(arg0);
    }
    fn_800DD4C4(arg0);
}
