#include "game.h"

void fn_800DD9A0(s32, s32);
extern u8 lbl_80219560[];

void fn_80070130(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & ~0x1704) | 0x2000);
    fn_800DD9A0(arg0, lbl_80219560);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
