#include "game.h"

extern f64 lbl_80202FE8[];

s32 fn_800FE6DC(void *arg0, void *arg1, s32 arg2) {
    f32 temp_f0;
    s32 var_r3;
    s32 var_r9;

    temp_f0 = (*(f32 *)((u8 *)arg0 + 0xF4));
    if (!(temp_f0 >= lbl_80202FE8[0])) {
        var_r9 = (s32) temp_f0;
    } else {
        var_r9 = (s32) ((f64) temp_f0 - lbl_80202FE8[0]) ^ 0x80000000;
    }
    if ((arg2 != 0) || ((u8) (*(u8 *)((u8 *)arg1 + 0x0)) > (u32) var_r9) || (var_r3 = 1, (((u32) var_r9 > (u8) (*(u8 *)((u8 *)arg1 + 0x1))) != 0))) {
        var_r3 = 0;
    }
    return var_r3;
}
