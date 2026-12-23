#include "game.h"

void fn_80073948(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(u16 *)((u8 *)arg0 + 0x7F6)) = -2;
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
    (*(u16 *)((u8 *)arg0 + 0x7F4)) = -2;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x2710;
}
