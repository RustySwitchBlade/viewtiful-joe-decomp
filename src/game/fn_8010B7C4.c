#include "game.h"

s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
f32 fn_800E93E8(f32, f32, f32);
void fn_800F9D48(s32);
void fn_800FE808(s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);

void fn_8010B7C4(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f13;
    u8 temp_r29;

    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x1100));
    temp_f31 = lbl_803381B0->value52484 * temp_f13;
    var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E93E8((*(f32 *)((u8 *)arg0 + 0x70)), (*(f32 *)((u8 *)arg0 + 0x2EC)), temp_f31 * 0.41887903f);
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
    temp_r29 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r29) {
    case 0:
        fn_800E348C(arg0, 0x4A, 0, 1, 4);
        (*(u16 *)((u8 *)arg0 + 0x10FC)) = (s16) temp_r29;
        (*(u16 *)((u8 *)arg0 + 0x10FE)) = (s16) temp_r29;
        fn_800F9D48(arg0);
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x92)) = 1U;

    case 1:
        fn_800E36CC(arg0);
        fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0x7F0)), (*(f32 *)((u8 *)arg0 + 0x2EC)));
        temp_f11 = (*(f32 *)((u8 *)arg0 + 0x64));
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x2D4));
        if ((temp_f11 <= temp_f12) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) && ((*(f32 *)((u8 *)arg0 + 0x7EC)) <= 0.0f)) {
            if (temp_f11 > (temp_f12 + 20.0f)) {
                fn_800FE8C0(arg0, 1, 0xF);
                return;
            }
            fn_800FE8C0(arg0, 1, 0);
            return;
        }
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (temp_f31 * 1.8f);
        return;
    }
}
