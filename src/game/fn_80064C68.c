#include "game.h"

void fn_80129E1C(s32, s32, s32);
extern f32 lbl_8033810C;

void fn_80064C68(s32 arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f11;
    f32 var_f13;

    if ((s32) (*(u8 *)((u8 *)arg1 + 0x92)) == 0) {
        fn_80129E1C(arg0, 0xB, 0);
        (*(u8 *)((u8 *)arg1 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg1 + 0x92)) + 1);
    }
    var_f11 = (*(f32 *)((u8 *)arg1 + 0x70));
    (*(f32 *)((u8 *)arg1 + 0x6C)) = (f32) ((lbl_8033810C * 0.17453294f) + (*(f32 *)((u8 *)arg1 + 0x6C)));
    if ((var_f11 >= 3.1415927f)) {
        do {
            temp_f0 = var_f11 - 6.2831855f;
            var_f11 = temp_f0;
        } while ((temp_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = temp_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg1 + 0x70));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0_2 = var_f13 + 6.2831855f;
            var_f13 = temp_f0_2;
        } while ((temp_f0_2 <= -3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = temp_f0_2;
    }
    if (((*(f32 *)((u8 *)arg1 + 0x6C)) >= 0.0f)) {
        (*(f32 *)((u8 *)arg1 + 0x6C)) = (f32) 0.0f;
    }
}
