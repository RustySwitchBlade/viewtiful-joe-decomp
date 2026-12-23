#include "game.h"

void fn_800DD9A0(void *, const void *);
extern f32 lbl_801FE2B0[];
extern u8 lbl_8021C32C[];
extern f32 lbl_8021C364[];

void fn_80094158(void *arg0) {
    register f32 temp_f0 asm("fr0") = lbl_801FE2B0[0];
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = 1;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = temp_f0;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x60000 | 0xB707) & 0xFFFFF8FF) | 0x10100000);
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800DD9A0(arg0, lbl_8021C32C);
    fn_800DD9A0(arg0, lbl_8021C364);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x190;
}
