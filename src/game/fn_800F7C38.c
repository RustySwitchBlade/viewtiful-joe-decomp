#include "game.h"

void fn_800DDA94(void *, void *, s32);
extern u8 lbl_802261FC[];

void fn_800F7C38(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB) | 0x10000 | 0x8000);
    fn_800DDA94(arg0, lbl_802261FC, 1);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
