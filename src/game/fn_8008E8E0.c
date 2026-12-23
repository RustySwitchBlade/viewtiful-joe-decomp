#include "game.h"

void fn_8008E8E0(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF48FB);
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
