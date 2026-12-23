#include "game.h"

void fn_800A28EC(void *, s32);
void fn_800A3E60(void *, void *, s32);
void fn_800A3EB0(void *);
void fn_800A402C(void *);
void fn_800DD4C4(void *);
void fn_8019C7CC(s32);
extern u8 lbl_8021C8E0[];
extern u8 lbl_8021C918[];
extern f32 lbl_80338160;

void fn_800998E0(void *arg0) {
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    lbl_80338160 = lbl_803381B0->value52484;
    if ((s32)temp_r0 == 0) {
        *(u8 *)((u8 *)arg0 + 0x15B) = (u8)temp_r0;
    }
    temp_r0_2 = *(u8 *)((u8 *)arg0 + 0x15B);
    if ((s32)temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021C918)[*(u8 *)((u8 *)arg0 + 0x90)](arg0);
    } else if ((s32)temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if (*(s32 *)((u8 *)arg0 + 0x7A8) < 0) {
        fn_8019C7CC(*(s32 *)((u8 *)arg0 + 0x1060));
        fn_800A402C(arg0);
        return;
    }
    if ((*(u32 *)((u8 *)arg0 + 0x90) & 0xFFFF0000) == 0x01000000 &&
        *(u8 *)((u8 *)arg0 + 0x95) != 1) {
        fn_800A3E60(arg0, lbl_8021C8E0, 1);
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
