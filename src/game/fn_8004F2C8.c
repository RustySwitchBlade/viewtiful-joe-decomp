#include "game.h"

void fn_8004D6F4(s32, s32, s32);
void fn_8004E598(s32, s32, s32);
void fn_800508F8(s32);
void fn_800DD9A0(s32, s32);
void fn_800E36CC(s32);
void fn_800FE664(s32, s32);
s32 fn_800FE6DC(s32, s32, u8);
s32 fn_80129E1C(s32, s32, s32);
extern u8 lbl_80217110[];
extern u8 lbl_802173F4[];

void fn_8004F2C8(void *arg0) {
    u8 temp_r30;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x92));
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_803381B0->value52484);
    switch ((s32) temp_r30) {
    case 0:
        fn_800FE664(arg0, lbl_80217110);
        fn_800DD9A0(arg0, lbl_802173F4);
        fn_80129E1C(arg0, 2, 0);
        fn_80129E1C(arg0, 0xE, 0);
        (*(u8 *)((u8 *)arg0 + 0x796)) = temp_r30;
        (*(f32 *)((u8 *)arg0 + 0x2EC)) = (f32) (*(f32 *)((u8 *)arg0 + 0x70));
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800FE6DC(arg0, lbl_80217110, (*(u8 *)((u8 *)arg0 + 0x796))) != 0) {
            fn_8004E598(arg0, 1, 0);
            fn_800508F8(arg0);
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        }

    case 2:
        fn_800E36CC(arg0);
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x10000) {
            fn_8004D6F4(arg0, 1, 0);
        }
        return;
    }
}
