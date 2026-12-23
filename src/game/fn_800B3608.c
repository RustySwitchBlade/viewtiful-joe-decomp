#include "game.h"

void fn_8019CAC0(s32);

void fn_800B3608(void *arg0) {
    s32 *var_r31;
    u32 var_r29;

    var_r29 = 0U;
    __asm__ volatile("" ::: "memory");
    var_r31 = arg0 + 0x8B4;
    do {
        { s32 temp_value = *var_r31; if (temp_value != 0) {
            fn_8019CAC0(temp_value);
            *var_r31 = 0;
        } }
        var_r29 += 1;
        var_r31 += 1;
    } while (var_r29 <= 0x1FU);
    (*(u16 *)((u8 *)arg0 + 0x1050)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x1041)) = 0;
    __asm__ volatile("" ::: "memory");
}
