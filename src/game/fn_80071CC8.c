#include "game.h"

void fn_800DD9A0(void *, void *);
extern u8 lbl_802196E8[];

void fn_80071CC8(void *arg0) {
    fn_800DD9A0(arg0, lbl_802196E8);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x2710;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
