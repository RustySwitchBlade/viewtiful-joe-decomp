#include "game.h"

void fn_80122EA4(void *arg0, s32 arg1, s16 arg2) {
    s32 var_r9;

    var_r9 = (*(s16 *)((u8 *)arg0 + 0x16)) + arg1;
    if (arg1 > 0) {
        if (var_r9 > arg2) {
            var_r9 = arg2;
        }
    } else {
        if (var_r9 < arg2) {
            var_r9 = arg2;
        }
    }
    (*(s16 *)((u8 *)arg0 + 0x16)) = var_r9;
    (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 1);
}
