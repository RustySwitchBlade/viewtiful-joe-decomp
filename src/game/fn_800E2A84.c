#include "game.h"

void fn_800E2A84(void) {
    s32 var_ctr;
    u16 temp_r0;
    void *var_r9;

    var_ctr = 6;
    var_r9 = (u8 *)lbl_803381B0 + 0x5234C;
    do {
        temp_r0 = (*(u16 *)((u8 *)var_r9 + 0x18)) & 0x20;
        if (temp_r0 == 0) {
            (*(u16 *)((u8 *)var_r9 + 0x18)) = temp_r0;
        }
        var_r9 += 0x24;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
