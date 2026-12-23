#include "game.h"

void fn_801247F4(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0xB)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xB)) | 1);
    (*(u16 *)((u8 *)arg0 + 0x46)) = (s16) ((*(u16 *)((u8 *)arg0 + 0x42)) << 8);
}
