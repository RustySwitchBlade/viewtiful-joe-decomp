#include "game.h"

extern f64 lbl_801FB948[];
extern f32 lbl_80338110;

void fn_80067DD0(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    f32 var_f2;

    if (fabs((*(f32 *)((u8 *)arg0 + 0x70))) < lbl_801FB948[0]) {
        var_f2 = 0.0f;
    } else {
        var_f2 = 3.1415927f;
    }
    var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E9408((*(f32 *)((u8 *)arg0 + 0x70)), var_f2, lbl_80338110 * 0.06981317f);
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
}
