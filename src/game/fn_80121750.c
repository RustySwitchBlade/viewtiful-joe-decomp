#include "game.h"

void fn_801220D0();

void fn_80121750(void *arg0, void *arg1, void *arg2) {
    s32 var_r9;
    u8 temp_r4;
    u8 temp_r5;
    u8 var_r0;

    var_r0 = (*(u8 *)((u8 *)arg1 + 0x1B));
    var_r9 = var_r0 & 0x80;
    if (var_r9 != 0) {
        var_r0 = (*(u8 *)((u8 *)arg2 + 0x5));
        var_r9 = var_r0 & 0x80;
        if (var_r9 != 0) {
            var_r9 = (*(s32 *)((u8 *)arg0 + 0x30));
            var_r0 = (*(u8 *)((u8 *)var_r9 + 0x4F));
        }
    }
    (*(u8 *)((u8 *)arg0 + 0x76)) = var_r0;
    temp_r4 = (*(u8 *)((u8 *)arg1 + 0x1C));
    if (!(temp_r4 & 0x80)) {
        (*(u8 *)((u8 *)arg0 + 0x77)) = temp_r4;
    } else {
        temp_r5 = (*(u8 *)((u8 *)arg2 + 0x11));
        var_r9 = temp_r5 & 0x80;
        if (var_r9 == 0) {
            (*(u8 *)((u8 *)arg0 + 0x77)) = temp_r5;
        } else {
            (*(u8 *)((u8 *)arg0 + 0x77)) = 0x7FU;
        }
    }
    fn_801220D0();
}
