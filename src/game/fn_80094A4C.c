#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A39E0(s32);
void fn_800DD4C4(s32);
void fn_8019C5C0(s32);
void fn_801A8DA8(s32);
extern u8 lbl_8021C470[];

void fn_80094A4C(void *arg0) {
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021C470)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C5C0((*(s32 *)((u8 *)arg0 + 0x1060)));
        fn_8019C5C0((*(s32 *)((u8 *)arg0 + 0x1064)));
        fn_8019C5C0((*(s32 *)((u8 *)arg0 + 0x1068)));
        fn_8019C5C0((*(s32 *)((u8 *)arg0 + 0x106C)));
        fn_800A39E0(arg0);
        fn_801A8DA8(arg0);
        fn_8019C5C0(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
