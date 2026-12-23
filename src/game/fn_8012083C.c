#include "game.h"

s32 fn_8012695C(s32, s32, s32);
extern u8 lbl_802D95C0[];

s32 fn_8012083C(s32 arg0, s32 arg1) {
    u8 *base = lbl_802D95C0;
    if (!(fn_8012695C((*(s32 *)(base + 0x18)), arg0, arg1) == 0)) {
    return -1;
    } else {
        if (!(fn_8012695C((*(s32 *)(base + 0x1C)), arg0, arg1) == 0)) {

        return -1;
        } else {
            return 0;
        }
    }
}
