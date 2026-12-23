#include "game.h"

s32 fn_80125F9C(s32);

void fn_801217C4(void *arg0, void *arg1, void *arg2) {
    s32 var_r9;
    u8 temp_r4;
    u8 temp_r5;
    u8 var_r0;

    var_r0 = (*(u8 *)((u8 *)arg1 + 0x1F));
    var_r9 = var_r0 & 0x80;
    if (var_r9 != 0) {
        var_r0 = (*(u8 *)((u8 *)arg2 + 0x7));
        var_r9 = var_r0 & 0x80;
        if (var_r9 != 0) {
            var_r0 = 0;
        }
    }
    (*(u8 *)((u8 *)arg0 + 0x79)) = var_r0;
    temp_r4 = (*(u8 *)((u8 *)arg1 + 0x20));
    if (!(temp_r4 & 0x80)) {
        (*(u8 *)((u8 *)arg0 + 0x7A)) = temp_r4;
    } else {
        temp_r5 = (*(u8 *)((u8 *)arg2 + 0x8));
        var_r9 = temp_r5 & 0x80;
        if (var_r9 == 0) {
            (*(u8 *)((u8 *)arg0 + 0x7A)) = temp_r5;
        } else {
            (*(u8 *)((u8 *)arg0 + 0x7A)) = 0U;
        }
    }
    (*(s32 *)((u8 *)arg0 + 0x44)) = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x79)));
    (*(s32 *)((u8 *)arg0 + 0x48)) = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x7A)));
}
