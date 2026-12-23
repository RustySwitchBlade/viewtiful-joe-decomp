#include "game.h"

void fn_801252E4(void *arg0) {
    s32 var_r10;

    var_r10 = 0x1FFFF;
    (*(s32 *)((u8 *)arg0 + 0xAC)) = (s32) (*(s32 *)((u8 *)arg0 + 0xA4));
    (*(s32 *)((u8 *)arg0 + 0xB0)) = (s32) (*(s32 *)((u8 *)arg0 + 0xA8));
    if ((*(s32 *)((u8 *)arg0 + 0x1C)) & 1) {
        var_r10 = 0xFFFF;
    }
    (*(s32 *)((u8 *)arg0 + 0xB4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x74)) + var_r10);
    (*(s32 *)((u8 *)arg0 + 0xB8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x78)) + var_r10);
}
