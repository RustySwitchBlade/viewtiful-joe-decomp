#include "game.h"

f32 fn_8018D474(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    register f32 var_f1 asm("fr1");
    s32 var_r3;

    var_r3 = arg0;
    var_f1 = farg0;
    if (arg1 != 0) {
        if (var_r3 > arg1) {
            var_r3 = arg1;
        }
        var_f1 = (((var_f1 - farg1) * (f32) (f64) var_r3) / (f32) (f64) arg1) + farg1;
    }
    return var_f1;
}
