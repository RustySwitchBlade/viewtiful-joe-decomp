#include "game.h"

s32 fn_800A0740(s32, s32);
void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern u8 lbl_8021F178[];

void fn_800BD158(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    fn_800DD9A0(arg0, lbl_8021F178);
    fn_800A0740(arg0, 0);
    fn_800FE8C0(arg0, 1, 0);
}
