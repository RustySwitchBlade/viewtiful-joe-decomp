#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800EBFB4(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x64;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 0.5f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 0.5f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 0.5f;
    fn_800FE8C0(arg0, 1, 0);
}
