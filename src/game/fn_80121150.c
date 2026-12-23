#include "game.h"

void fn_80121150(void *arg0, void *arg1, s32 arg2) {
    if (arg2 == 0x20) {
        (*(u8 *)((u8 *)arg0 + 0x79)) = (u8) (*(u8 *)((u8 *)arg1 + 0x1F));
        (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 4);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x7A)) = (u8) (*(u8 *)((u8 *)arg1 + 0x20));
    (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 8);
}
