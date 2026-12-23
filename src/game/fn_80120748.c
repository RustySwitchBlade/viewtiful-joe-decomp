#include "game.h"

s32 fn_80126908(s32, s32);
extern u8 lbl_802D95C0[];

s32 fn_80120748(s32 arg0) {
    s32 copy = arg0;
    u8 *base = lbl_802D95C0;
    if (!(fn_80126908((*(s32 *)(base + 0x18)), copy) == 0)) {
    return -1;
    } else {
        if (!(fn_80126908((*(s32 *)(base + 0x1C)), copy) == 0)) {

        return -1;
        }
            return 0;
    }
}
