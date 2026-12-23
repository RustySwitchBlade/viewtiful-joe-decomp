#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern u8 lbl_8021E800[];

void fn_800B774C(void *arg0) {
    u16 temp_r0;
    u8 temp_r11;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r11 == 0) {
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
            (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        if ((s32) ((*(s32 *)((u8 *)arg0 + 0x2FC)) & 0xFF000000) != 0x7F000000) {
            if ((*(f32 *)((u8 *)arg0 + 0x64)) < (*(f32 *)((u8 *)arg0 + 0x2D4))) {
                (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r11;
                (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
                (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2D4));
                (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2D4));
                __asm__ volatile("" ::: "memory");
                (*(s32 *)((u8 *)arg0 + 0x7E8)) = (s32) temp_r11;
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021E800)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        }
        if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 1) {
            (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
        }
    } else if ((s32) temp_r11 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
