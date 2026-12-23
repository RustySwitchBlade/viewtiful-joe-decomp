#include "game.h"

void fn_800EA56C(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    (*(u8 *)((u8 *)arg0 + 0x277)) = arg4;
    (*(u8 *)((u8 *)arg0 + 0x274)) = arg1;
    (*(u8 *)((u8 *)arg0 + 0x275)) = arg2;
    (*(u8 *)((u8 *)arg0 + 0x276)) = arg3;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
}
