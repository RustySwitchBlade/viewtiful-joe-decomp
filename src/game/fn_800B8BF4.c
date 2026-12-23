#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800B8BF4(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x64;
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 0.3f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 0.3f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 0.3f;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 40.0f;
    fn_800FE8C0(arg0, 1, 0);
}
