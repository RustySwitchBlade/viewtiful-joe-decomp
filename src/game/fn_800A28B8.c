#include "game.h"

s32 fn_800A28B8(s32 arg0) {
    s32 var_r9;

    var_r9 = arg0;
    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        var_r9 *= 2;
    }
    if (lbl_803381B0->flags574 & 0x40000000) {
        return 0x4E20;
    }
    return var_r9;
}
