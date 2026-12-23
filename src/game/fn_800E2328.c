#include "game.h"

void memset();

void fn_800E2328(void) {
    s32 var_ctr;
    u8 *var_r31;

    var_r31 = &lbl_803381B0->pad1DD0[0x5057C];
    memset(var_r31, 0, 0xD8, var_ctr);
    var_ctr = 6;
    do {
        (*(f32 *)((u8 *)var_r31 + 0xC)) = (f32) 512.0f;
        (*(f32 *)((u8 *)var_r31 + 0x10)) = (f32) 448.0f;
        (*(f32 *)((u8 *)var_r31 + 0x14)) = (f32) 0.0f;
        var_r31 += 0x24;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
