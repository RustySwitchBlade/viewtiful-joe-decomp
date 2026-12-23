#include "game.h"

f32 fn_800E93E8(f32, f32, f32);
extern f32 lbl_8033810C;

void fn_80064844(void *arg0, void *arg1) {
    register f32 temp_f0 asm("fr0");
    register f32 temp_f13 asm("fr13");
    register f32 var_f0 asm("fr0");
    register f32 var_f13 asm("fr13");
    register void *temp_r9 asm("r9");

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x1068));
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x64));
    var_f0 = (*(f32 *)((u8 *)arg1 + 0x70)) + fn_800E93E8((*(f32 *)((u8 *)temp_r9 + 0x64)) + temp_f13, 0.0f, lbl_8033810C * 0.17453293f);
    (*(f32 *)((u8 *)arg1 + 0x70)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg1 + 0x70));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = temp_f0;
    }
}
