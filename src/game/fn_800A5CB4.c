#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800A5CB4(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFBF8FB) | 0x100000 | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x277)) = 1;
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 1.0f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 1.0f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 1.0f;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
    fn_800FE8C0(arg0, 1, (*(u8 *)((u8 *)arg0 + 0x95)));
}
