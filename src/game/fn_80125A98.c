#include "game.h"

extern u8 lbl_802EACE4[];

void fn_80125A98(void) {
    void *var_r9;
    s32 var_ctr;

    var_ctr = 4;
    var_r9 = lbl_802EACE4;
    do {
        if (((s32) (*(u16 *)((u8 *)var_r9 + 0x0)) != 0) && ((s32) (*(u8 *)((u8 *)var_r9 + 0x9)) == 5)) {
            (*(u16 *)((u8 *)var_r9 + 0x0)) = 0U;
        }
        var_r9 += 0x14C;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
