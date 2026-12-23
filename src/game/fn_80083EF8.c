#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_80129E1C(void *, s32, s32);
void fn_801A8D30(void *, f32);
extern f32 lbl_801FD510[];
extern u8 lbl_8021B130[];

void fn_80083EF8(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f31;

    temp_f31 = lbl_803381B0->value52484;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 0) {
        fn_801A8D30(arg0, 1.0f);
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x1000);
        fn_80129E1C(arg0, 0, 1);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x796)) != 0) {
        fn_800FE8C0(arg0, 3, 0);
        return;
    }
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - temp_f31;
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f0;
        if (temp_f0 < -5.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -5.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
    }
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 40.0f;
    if ((*(f32 *)((u8 *)arg0 + 0x64)) < temp_f13) {
        register int zero asm("r0");
        zero = 0;
        (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f13;
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f13;
        (*(s32 *)((u8 *)arg0 + 0x7E8)) = zero;
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = zero;
    }
    if (((*(f32 *)((u8 *)arg0 + 0x64)) <= ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 40.0f))) {
        fn_800FE8C0(arg0, 3, 0);
    } else {
        fn_800DD9A0(arg0, lbl_8021B130);
    }
    temp_f0_2 = (temp_f31 * 0.06f) + (*(f32 *)((u8 *)arg0 + 0x6C));
    (*(f32 *)((u8 *)arg0 + 0x6C)) = temp_f0_2;
    if (temp_f0_2 > 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x6C)) = (f32) 0.0f;
    }
    temp_f13_2 = temp_f31 * 0.03f;
    temp_f0_3 = (*(f32 *)((u8 *)arg0 + 0x78)) + temp_f13_2;
    (*(f32 *)((u8 *)arg0 + 0x78)) = temp_f0_3;
    if (temp_f0_3 > 1.0f) {
        (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 1.0f;
    }
    temp_f0_4 = (*(f32 *)((u8 *)arg0 + 0x7C)) + temp_f13_2;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = temp_f0_4;
    if (temp_f0_4 > 1.0f) {
        (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 1.0f;
    }
    temp_f0_5 = (*(f32 *)((u8 *)arg0 + 0x80)) + temp_f13_2;
    (*(f32 *)((u8 *)arg0 + 0x80)) = temp_f0_5;
    if (temp_f0_5 > 1.0f) {
        (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 1.0f;
    }
}
