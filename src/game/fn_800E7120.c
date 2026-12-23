#include "game.h"

void PSMTXIdentity();
void fn_801A5F10(void *, s32, s32);

void fn_800E7120(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x178)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x178)) | 4);
    PSMTXIdentity();
    fn_801A5F10(arg0, (*(s32 *)((u8 *)arg0 + 0x84)), (*(s32 *)((u8 *)arg0 + 0xC8)));
}
