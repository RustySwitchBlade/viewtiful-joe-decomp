#include "game.h"

void fn_80067D0C(s32);
void fn_80068610(s32, f32, f32);
s32 fn_80068FE4(s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_80338110;

void fn_80066D2C(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    f32 var_f2;

    fn_80067D0C(arg0);
    if ((*(f32 *)((u8 *)arg0 + 0x68)) < 24827.5f) {
        var_f2 = 3.1415927f;
    } else {
        var_f2 = 0.0f;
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
    if (fn_80068FE4(arg0) != 0) {
        fn_80068610(arg0, -15.0f, 1.0f);
        return;
    }
    fn_800FE8C0(arg0, 1, 0xA);
}
