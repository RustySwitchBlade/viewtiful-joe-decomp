#include "game.h"

void fn_800C468C(void) {
    s16 *var_r9;
    s32 var_ctr;

    var_ctr = 0x500;
    var_r9 = (u8 *)lbl_803381B0 + 0x4D708;
    do {
        *var_r9 = -1;
        var_r9 += 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
    (*(u16 *)((u8 *)lbl_803381B0 + 0x4E108)) = 0;
}
