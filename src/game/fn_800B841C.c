#include "game.h"

void fn_800B841C(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x190;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10100000);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = 1;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
