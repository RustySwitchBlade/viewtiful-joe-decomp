#include "game.h"

void fn_80124768(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x9)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x20)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x20)) & 0xFFFFFFFE);
    (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) | 4);
}
