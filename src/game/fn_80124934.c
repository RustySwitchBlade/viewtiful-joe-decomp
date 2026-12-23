#include "game.h"

void fn_80124974(s32);
extern u16 lbl_802D95E0[];

s32 fn_80124934(s32 arg0) {
    s32 temp_r9;

    temp_r9 = lbl_802D95E0[0] & 0x20;
    if (temp_r9 != 0) {
        fn_80124974(arg0);
        return 1;
    }
    return 0;
}
