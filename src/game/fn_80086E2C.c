#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A3E60(s32, s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern u8 lbl_8021B724[];
extern u8 lbl_8021B75C[];
extern f32 lbl_80338134;

void fn_80086E2C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f12;
    u16 temp_r0;
    register s32 var_r11 asm("r11");

    temp_r0 = lbl_803381B0->value52430;
    lbl_80338134 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        var_r11 = player->mode15B;
    } else {
        var_r11 = (*(u8 *)((u8 *)arg0 + 0x15B));
    }
    if ((s32) var_r11 == 0) {
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (lbl_80338134 * 1.8f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f0;
        if (temp_f0 < -20.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -20.0f;
        }
        temp_f11 = (*(f32 *)((u8 *)arg0 + 0x2E0));
        temp_f0_2 = ((*(f32 *)((u8 *)arg0 + 0x7EC)) * lbl_80338134) + (*(f32 *)((u8 *)arg0 + 0x64));
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0_2;
        if (temp_f0_2 > temp_f11) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f11;
        }
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 600.0f;
        if (((*(f32 *)((u8 *)arg0 + 0x64)) <= temp_f12)) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f12;
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
        }
        ((void (**)(void *))lbl_8021B75C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) (*(u8 *)((u8 *)arg0 + 0x15B)) == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        fn_800A3E60(arg0, lbl_8021B724, 1);
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
