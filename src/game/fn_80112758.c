#include "game.h"

u8 *fn_801100B8();

u8 *fn_80112758(void) {
    u32 temp_r0;
    u8 *var_r3;

    temp_r0 = lbl_803381B0->flagsA70;
    var_r3 = &lbl_803381B0->resetArea[0x84];
    if (temp_r0 & 0x4000) {
        lbl_803381B0->flagsA70 = temp_r0 | 0x08000000;
        var_r3 = fn_801100B8();
    }
    return var_r3;
}
