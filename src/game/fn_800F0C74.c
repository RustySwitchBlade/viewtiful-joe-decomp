#include "game.h"

void fn_800DD9A0(s32, s32);
extern u8 lbl_80225724[];

void fn_800F0C74(void *arg0) {
    fn_800DD9A0(arg0, lbl_80225724);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB) | 0x10000);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
    (*(u16 *)((u8 *)arg0 + 0x9C)) = 0;
}
