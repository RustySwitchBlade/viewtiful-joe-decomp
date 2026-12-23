#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern u8 lbl_8021F120[];
extern u8 lbl_8021F140[];

void fn_800BCFB8(void *arg0) {
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13_2;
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
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f11 * 1.8f);
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13_2;
            if (temp_f13_2 < -22.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -22.0f;
            }
            (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f11) + (*(f32 *)((u8 *)arg0 + 0x64)));
        }
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 35.0f;
        if (((*(f32 *)((u8 *)arg0 + 0x64)) < temp_f12) && ((s32) ((*(s32 *)((u8 *)arg0 + 0x2FC)) & 0xFF000000) != 0x7F000000)) {
            {register s32 zero __asm__("r0") = 0;
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
            (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = zero;
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f12;
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = zero;
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021F120)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        }
        (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_3 = (*(s32 *)((u8 *)arg0 + 0x7A8));
    if (temp_r0_3 < 0) {
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_3 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021F140);
    }
    fn_800DD4C4(arg0);
}
