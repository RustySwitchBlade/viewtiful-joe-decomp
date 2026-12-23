#include "game.h"

f32 fn_800E93E8(f32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
void *fn_8019D610(s32, s32);

void fn_800BC84C(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    register u8 temp_r0 asm("r0");
    u8 temp_r11;

    var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E93E8((*(f32 *)((u8 *)arg0 + 0x70)), (*(f32 *)((u8 *)arg0 + 0x2EC)), lbl_803381B0->value52484 * 0.10471976f);
    (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg0 + 0x70));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
    }
    switch ((*(u8 *)((u8 *)arg0 + 0x92))) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        if (((*(f32 *)((u8 *)arg0 + 0x64)) <= ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 50.0f)) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0)) {
            (*(f32 *)((u8 *)fn_8019D610((*(s32 *)((u8 *)arg0 + 0x84)), 0) + 0x64)) = (f32) 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = 0;
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 9.6f;
            (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
            (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000100;
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (((*(f32 *)((u8 *)arg0 + 0x64)) <= ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 50.0f)) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = (*(u8 *)((u8 *)arg0 + 0x92)) + 1;
            if ((*(u8 *)((u8 *)arg0 + 0x92)) > 3) {
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
                fn_800FE8C0(arg0, 1, 0);
                return;
            }
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x7EC)) * 0.4f);
        }
        break;
    }
}
