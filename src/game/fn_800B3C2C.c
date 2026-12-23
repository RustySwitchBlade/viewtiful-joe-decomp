#include "game.h"

f32 fn_80032E28(s32);
void fn_800A42C4(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
f32 fn_800E93E8(f32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129E1C(s32, s32, s32);
s32 fn_8019D630();

void fn_800B3C2C(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f13;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) + temp_f31);
    switch ((s32) temp_r0) {
    case 0:
        fn_800A42C4(arg0, 0x8000000D, 0, 0, 3);
        fn_80129E1C(arg0, (fn_8019D630() & 3) + 0x19, 0);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        temp_f1 = fn_80032E28(arg0);
        (*(f32 *)((u8 *)arg0 + 0x2EC)) = temp_f1;
        var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E93E8((*(f32 *)((u8 *)arg0 + 0x70)), temp_f1, temp_f31 * 0.10471976f);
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
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x10000) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x91)) == 0x26) {
                fn_800FE8C0(arg0, 1, 0x23);
                return;
            }
            fn_800FE8C0(arg0, 1, 1);
        } else {
            return;
        }
        break;
    }
}
