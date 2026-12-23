#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern u8 lbl_8021EAD8[];

void fn_800B877C(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x40;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x100000);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r9;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    fn_800DD9A0(arg0, lbl_8021EAD8);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    fn_800FE8C0(arg0, 1, 0);
}
