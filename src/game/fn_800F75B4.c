#include "game.h"

void fn_800DDA94(s32, s32, s32);
extern u8 lbl_8022616C[];
extern u8 lbl_802261A4[];

void fn_800F75B4(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000 | 0xB000);
    fn_800DDA94(arg0, lbl_8022616C, (void *)1);
    fn_800DDA94(arg0, lbl_802261A4, 1);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
