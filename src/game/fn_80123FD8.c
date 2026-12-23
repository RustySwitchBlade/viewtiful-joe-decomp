#include "game.h"

s32fn_80125A48();

s32 fn_80123FD8(s32 arg0, s32 arg1, s8 arg2) {
    void *temp_r3;

    temp_r3 = fn_80125A48();
    if (temp_r3 == NULL) {
        return 1;
    }
    if (arg1 & 2) {
        (*(u8 *)((u8 *)temp_r3 + 0x28)) = arg2;
    }
    if (arg1 & 4) {
        (*(u8 *)((u8 *)temp_r3 + 0x29)) = arg2;
    }
    if (arg1 & 8) {
        (*(u8 *)((u8 *)temp_r3 + 0x2A)) = arg2;
    }
    if (arg1 & 0x20) {
        (*(u8 *)((u8 *)temp_r3 + 0x2C)) = arg2;
    }
    if (arg1 & 0x40) {
        (*(u8 *)((u8 *)temp_r3 + 0x2D)) = arg2;
    }
    if (arg1 & 0x800) {
        (*(u8 *)((u8 *)temp_r3 + 0x25)) = arg2;
    }
    return 0;
}
