#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800F4448(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 0.2f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 0.2f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 0.2f;
    fn_800FE8C0(arg0, 1, 0);
}
