#include "game.h"

void fn_80074114(void *arg0, void *arg1) {
    if (!((*(s32 *)((u8 *)arg0 + 0xA14)) & 0x20000000)) {
        (*(s32 *)((u8 *)arg1 + 0x28)) = (s32) ((*(s32 *)((u8 *)arg1 + 0x28)) & 0xBFFFFFFF);
        return;
    }
    (*(s32 *)((u8 *)arg1 + 0x28)) = (s32) ((*(s32 *)((u8 *)arg1 + 0x28)) | 0x40000000);
}
