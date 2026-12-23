#include "game.h"

void fn_800E2418(u8 *);

void fn_800E23A0(s32 arg0) {
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r31;
    s32 var_r31_2;

    if (arg0 == 0) {
        var_r30 = 2;
        var_r31 = 0x5234C;
        do {
            fn_800E2418(&lbl_803381B0->pad0[var_r31]);
            var_r31 += 0x24;
            var_r30 -= 1;
        } while (var_r30 != 0);
        return;
    }
    var_r30_2 = 4;
    var_r31_2 = 0x52394;
    do {
        fn_800E2418(&lbl_803381B0->pad0[var_r31_2]);
        var_r31_2 += 0x24;
        var_r30_2 -= 1;
    } while (var_r30_2 != 0);
}
