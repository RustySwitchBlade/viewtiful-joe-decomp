#include "game.h"

void fn_800E348C(void *, s32);

void fn_800A42C4(void *arg0, s32 arg1) {
    s32 var_r0;
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xB8C));
        var_r4 &= 0x7FFFFFFF;
    } else {
        var_r0 = (*(s32 *)((u8 *)(*(s32 *)((u8 *)lbl_803381B0 + 0x5AC)) + 0xC));
    }
    (*(s32 *)((u8 *)arg0 + 0x168)) = var_r0;
    fn_800E348C(arg0, var_r4);
}
