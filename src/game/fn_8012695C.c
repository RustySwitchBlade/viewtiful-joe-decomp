#include "game.h"

extern u8 lbl_802DA3B4[];

void *fn_8012695C(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_ctr;
    void *var_r3;

    var_r3 = (arg0 * 0xA00) + lbl_802DA3B4;
    var_ctr = 0x40;
loop_1:
    if (((s32) (*(u16 *)((u8 *)var_r3 + 0x0)) == 0) || ((s32) (*(u8 *)((u8 *)var_r3 + 0x4)) != 2) || ((s32) (*(u16 *)((u8 *)var_r3 + 0x8)) != arg1) || ((s32) (*(u16 *)((u8 *)var_r3 + 0xA)) != arg2)) {
        var_r3 += 0x28;
        var_ctr -= 1;
        if (var_ctr == 0) {
            return NULL;
        }
        goto loop_1;
    }
    return var_r3;
}
