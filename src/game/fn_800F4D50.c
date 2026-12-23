#include "game.h"

void fn_800F4D50(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
