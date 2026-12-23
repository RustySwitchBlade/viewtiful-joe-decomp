#include "game.h"

f32 fn_800E9F74(s32);
extern f32 lbl_802022A0[];
extern f32 lbl_802022A4[];

void fn_800EA358(void) {
    f32 var_f1;

    var_f1 = fn_800E9F74(8);
    if ((var_f1 >= lbl_802022A0[0])) {
        do {
            var_f1 -= lbl_802022A0[0];
        } while ((var_f1 >= lbl_802022A0[0]));
    }
    if ((var_f1 <= lbl_802022A4[0])) {
        do {
            var_f1 += lbl_802022A0[0];
        } while ((var_f1 <= lbl_802022A4[0]));
    }
}
