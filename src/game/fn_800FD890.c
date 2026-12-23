#include "game.h"

void fn_8019CAC0(s32);

void fn_800FD890(s32 arg0) {
    s32 *var_r31;
    s32 temp_r0;
    s32 temp_r30;
    register s32 var_r29 asm("r29");
    u32 var_r27;

    var_r27 = 0U;
    __asm__ volatile("" ::: "memory");
    var_r31 = arg0 + 0x834;
    var_r29 = 0;
    do {
        temp_r0 = *var_r31;
        if (temp_r0 != 0) {
            fn_8019CAC0(temp_r0);
            *var_r31 = 0;
        }
        var_r27 += 1;
        temp_r30 = arg0 + 0x8B4;
        var_r31 += 1;
        { s32 temp_value = *(s32 *)((u8 *)temp_r30 + var_r29); if (temp_value != 0) {
            fn_8019CAC0(temp_value);
            *(s32 *)((u8 *)temp_r30 + var_r29) = 0;
        } }
        var_r29 += 4;
    } while (var_r27 <= 0x1FU);
}
