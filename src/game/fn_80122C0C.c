#include "game.h"

void fn_80122FB8(s32);
extern u16 lbl_802D95E0[];

s32 fn_80122C0C(s32 arg0) {
    s32 temp_r9;

    temp_r9 = lbl_802D95E0[0] & 0x40;
    if (temp_r9 != 0) {
        fn_80122FB8(arg0);
        return 1;
    }
    return 0;
}
