#include "game.h"

void fn_8002DBE0(s32, s32, s32);
f32 fn_80032E28(s32);
s32 fn_800A42C4(s32, s32, s32, s32, s32);
s8 fn_800ADC24(s32);
void fn_800ADC84(s32);
void fn_800E36CC(s32);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_8019D6A4();
extern f32 lbl_801FF578[];

void fn_800AE1F0(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f13;
    s8 temp_r3;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) - temp_f31);
    switch ((s32) temp_r0) {
    case 0:
        (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
        temp_r3 = fn_800ADC24(arg0);
        if (temp_r3 == 0) {
            (*(u8 *)((u8 *)arg0 + 0x7E7)) = temp_r3;
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFDF);
            (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x9000);
            fn_8002DBE0(arg0, 0, 0);
            fn_800A42C4(arg0, 0, 0, 0x80000001, 8);
            temp_f1 = (fn_8019D6A4() * 6.0f) + 20.0f;
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f1;
        case 1:
            temp_f1_2 = fn_80032E28(arg0);
            (*(f32 *)((u8 *)arg0 + 0x2EC)) = temp_f1_2;
            var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E93E8((*(f32 *)((u8 *)arg0 + 0x70)), temp_f1_2, temp_f31 * 0.10471976f);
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
            fn_800E36CC(arg0);
            if (!(lbl_803381B0->flagsA70 & 0x8000) && ((*(f32 *)((u8 *)arg0 + 0xA4)) < 0.0f)) {
                fn_800ADC84(arg0);
            }
        }
        return;
    }
}
