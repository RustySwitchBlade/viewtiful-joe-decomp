#include "game.h"

void fn_80122DDC(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 1);
    (*(u16 *)((u8 *)arg0 + 0x16)) = (s16) ((*(u16 *)((u8 *)arg0 + 0x10)) << 8);
}
