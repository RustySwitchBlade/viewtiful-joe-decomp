#include "game.h"

extern f32 lbl_8033810C;

void fn_80064BAC(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f12;
    f32 var_f13;

    var_f12 = (*(f32 *)((u8 *)arg1 + 0x70));
    (*(f32 *)((u8 *)arg1 + 0x6C)) = (f32) ((*(f32 *)((u8 *)arg1 + 0x6C)) - (lbl_8033810C * 0.17453294f));
    if ((var_f12 >= 3.1415927f)) {
        do {
            temp_f0 = var_f12 - 6.2831855f;
            var_f12 = temp_f0;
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
    if (((*(f32 *)((u8 *)arg1 + 0x6C)) <= -2.792527f)) {
        (*(f32 *)((u8 *)arg1 + 0x6C)) = (f32) -2.792527f;
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) | 0x10000000);
    }
}
