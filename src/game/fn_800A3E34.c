#include "game.h"

void fn_800A3E34(void *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4, s8 arg5) {
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = arg1;
    (*(u16 *)((u8 *)arg0 + 0xFAE)) = arg1;
    (*(u16 *)((u8 *)arg0 + 0x2CA)) = arg2;
    if (arg3 == 0) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x100000);
    }
    (*(u16 *)((u8 *)arg0 + 0x832)) = arg4;
    (*(u8 *)((u8 *)arg0 + 0x1265)) = arg5;
}
