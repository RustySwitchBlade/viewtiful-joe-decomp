#include "game.h"

s32 fn_801206C8(s32);
void fn_8012A094(s32, s32);
f32 fn_8012A898(s32, s32);

void fn_8012A7CC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 temp_f1;

    { s32 temp_value = *arg0; if (temp_value != 0) {
        if (fn_801206C8(temp_value) == 0) {
            register s32 zero __asm__("r0") = 0;
            __asm__ volatile("" : : "r"(zero));
            *arg0 = zero;
            return;
        }
        temp_f1 = fn_8012A898(arg1, arg2) * (f32) (f64) arg3;
        fn_8012A094(*arg0, (s16) temp_f1);
        if ((arg2 & 0x10) && (lbl_803381B0->flagsAA4 & 0x40000000)) {
            fn_8012A094(*arg0, 0);
        }
    } }
}
