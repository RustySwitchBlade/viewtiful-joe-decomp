#include "game.h"

extern u8 lbl_802D95C0[];
extern u8 lbl_802DA3B4[];

u16 *fn_801268AC(void) {
    u8 *base = lbl_802D95C0;
    s32 var_ctr;
    u16 *var_r3;

    if ((*(u16 *)(base + 0x20)) & 0x10) {
        return NULL;
    }
    var_ctr = 0x40;
    var_r3 = ((*(s32 *)(base + 0x18)) * 0xA00) + lbl_802DA3B4;
loop_3:
    if ((s32) *var_r3 != 0) {
        var_r3 += 20;
        var_ctr -= 1;
        if (var_ctr == 0) {
            return NULL;
        }
        goto loop_3;
    }
    return var_r3;
}
