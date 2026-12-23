#include "game.h"

void fn_800F886C(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0x9C)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
