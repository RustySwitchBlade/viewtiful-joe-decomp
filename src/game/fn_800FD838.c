#include "game.h"

s32 fn_8019CAC0(s32);

void fn_800FD838(s32 arg0) {
    s32 *var_r31;
    s32 temp_r0;
    u16 var_r3;
    u32 var_r30;

    var_r31 = arg0 + 0x8B4;
    var_r30 = 0U;
    do {
        temp_r0 = *var_r31;
        var_r30 += 1;
        var_r3 = temp_r0;
        if (temp_r0 != 0) {
            var_r3 = fn_8019CAC0(temp_r0);
            *var_r31 = 0;
        }
        var_r31 += 1;
    } while (var_r30 <= 0x13U);
    return var_r3;
}
