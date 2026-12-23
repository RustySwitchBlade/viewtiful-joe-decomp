#include "game.h"

void fn_8008845C(s32);
void fn_800A28EC(s32, s32);
void fn_800A3E60(s32, s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_8019CAC0(s32);
extern u8 lbl_8021B778[];
extern u8 lbl_8021B8C8[];
extern u8 lbl_8021B9A8[];
extern f32 lbl_80338138;

void fn_800879C0(void *arg0) {
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    lbl_80338138 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021B9A8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019CAC0((*(s32 *)((u8 *)arg0 + 0xFE0)));
        fn_800A402C(arg0);
        return;
    }
    (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x270)) * lbl_80338138) + (*(f32 *)((u8 *)arg0 + 0x68)));
    if ((*(s32 *)((u8 *)arg0 + 0x8C)) & 4) {
        fn_8008845C(arg0);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 2) {
            fn_800A3E60(arg0, lbl_8021B8C8, 3);
        } else {
            fn_800A3E60(arg0, lbl_8021B778, 2);
        }
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
