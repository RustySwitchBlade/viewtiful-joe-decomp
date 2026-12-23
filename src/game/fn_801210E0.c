#include "game.h"

void fn_801210E0(void *arg0, void *arg1, s32 arg2) {
    if (arg2 == 2) {
        (*(u8 *)((u8 *)arg0 + 0x76)) = (u8) (*(u8 *)((u8 *)arg1 + 0x1B));
    } else {
        (*(u8 *)((u8 *)arg0 + 0x77)) = (u8) (*(u8 *)((u8 *)arg1 + 0x1C));
    }
    (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 2);
}
