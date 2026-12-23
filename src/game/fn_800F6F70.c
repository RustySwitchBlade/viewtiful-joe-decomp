#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800F6F70(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
    fn_800FE8C0(arg0, 1, 0);
}
