#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80084C40(void *arg0) {
    s32 temp_r9;

    temp_r9 = ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF68FB) | 0x100000;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = temp_r9;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    fn_800FE8C0(arg0, 1, 0);
}
