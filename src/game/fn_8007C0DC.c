#include "game.h"

void fn_8007C0DC(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x320;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10100000);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
