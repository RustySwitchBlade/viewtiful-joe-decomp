#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
void fn_8019C5C0(s32);
extern u8 lbl_8021A384[];
extern u8 lbl_8021A464[];

void fn_80078D74(void *arg0) {
    f32 temp_f11;
    f32 temp_f13;
    s32 temp_r0_3;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    temp_f11 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f11 * 1.8f);
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13;
            if (temp_f13 < -22.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -22.0f;
            }
            (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f11) + (*(f32 *)((u8 *)arg0 + 0x64)));
        }
        if (((*(f32 *)((u8 *)arg0 + 0x2D4)) <= -32000.0f)) {
            (*(f32 *)((u8 *)arg0 + 0x2D4)) = (f32) 0.0f;
        }
        if ((*(f32 *)((u8 *)arg0 + 0x64)) < (*(f32 *)((u8 *)arg0 + 0x2D4))) {
            register int zero asm("r0");
            zero = 0;
            (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2D4));
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2D4));
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = zero;
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = zero;
        }
        ((void (**)(void *))lbl_8021A464)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 1) {
            (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_3 = (*(s32 *)((u8 *)arg0 + 0x7A8));
    if (temp_r0_3 < 0) {
        fn_8019C5C0(arg0);
        return;
    }
    if (!(temp_r0_3 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021A384);
    }
    fn_800DD4C4(arg0);
}
