#include "game.h"

void fn_80005378(s32, s32, f32);
void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129E1C(s32, s32, s32);
void fn_8019BF80(s32);
extern f32 lbl_80200494[];
extern u8 lbl_8021F454[];

void fn_800BF4A0(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x8FFFFFFF);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
            fn_80005378(2, 0x50, 12.0f);
        }
        fn_8019BF80(5);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 24.0f;
        (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) 1.5707964f;
        (*(f32 *)((u8 *)arg0 + 0x74)) = (f32) 1.5707964f;
        fn_80129E1C(arg0, 1, 1);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        fn_800DD9A0(arg0, lbl_8021F454);
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + temp_f31;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if ((temp_f0 >= 30.0f)) {
            fn_80129E1C(arg0, 0, 1);
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
                fn_800FE8C0(arg0, 1, 1);
                return;
            }
            fn_800FE8C0(arg0, 1, 3);
        } else {
            return;
        }
        break;
    }
}
