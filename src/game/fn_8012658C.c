#include "game.h"

extern u8 lbl_802DB7B4[];

void *fn_8012658C(s32 arg0) {
    void *var_r3;
    s32 var_ctr;

    var_ctr = 0x40;
    var_r3 = lbl_802DB7B4;
loop_1:
    if (((s32) (*(u16 *)((u8 *)var_r3 + 0x0)) == 0) || ((s32) (*(u8 *)((u8 *)var_r3 + 0xA)) != 1) || ((s32) (*(s32 *)((u8 *)var_r3 + 0x4)) != arg0)) {
        var_r3 += 0x20;
        var_ctr -= 1;
        if (var_ctr == 0) {
            return NULL;
        }
        goto loop_1;
    }
    return var_r3;
}
