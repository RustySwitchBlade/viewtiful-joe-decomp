#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800EC72C(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x40;
    (*(f32 *)((u8 *)arg0 + 0x74)) = (f32) 1.5707964f;
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 1.4f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 1.4f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 1.4f;
    fn_800FE8C0(arg0, 1, 0);
}
