#include "game.h"

void fn_801248F8(void *arg0, s32 arg1, s16 arg2) {
    s32 var_r9;

    var_r9 = (*(s16 *)((u8 *)arg0 + 0x46)) + arg1;
    if (arg1 > 0) {
        if (var_r9 > arg2) {
            var_r9 = arg2;
        }
    } else {
        if (var_r9 < arg2) {
            var_r9 = arg2;
        }
    }
    (*(s16 *)((u8 *)arg0 + 0x46)) = var_r9;
    (*(u8 *)((u8 *)arg0 + 0xB)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xB)) | 1);
}
