#include "game.h"

f32 cosf(f32);
f32 sinf(f32);

void fn_80089780(void *arg0) {
    f32 temp_f0;
    f32 temp_f28;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f0;
    f32 var_f13;

    temp_f28 = lbl_803381B0->value52484;
    var_f0 = (temp_f28 * 0.05f) + (*(f32 *)((u8 *)arg0 + 0x7AC));
    (*(f32 *)((u8 *)arg0 + 0x7AC)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x7AC)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg0 + 0x7AC));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x7AC)) = temp_f0;
    }
    temp_f31 = cosf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 100.0f * temp_f28;
    (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) ((sinf(3.1415927f) * 100.0f * 0.5f) + temp_f31);
    temp_f31_2 = sinf((*(f32 *)((u8 *)arg0 + 0x7AC))) * 100.0f * temp_f28;
    (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) (temp_f31_2 - (sinf(3.1415927f) * 100.0f * 0.5f));
}
