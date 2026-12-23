#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_8019C7CC(s32);
extern u8 lbl_8021BC98[];
extern f32 lbl_8033813C;

void fn_8008A58C(void *arg0) {
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    lbl_8033813C = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021BC98)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x1060)));
        fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x1064)));
        fn_800A402C(arg0);
        return;
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
