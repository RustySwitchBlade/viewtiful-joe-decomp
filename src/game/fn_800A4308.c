#include "game.h"


void fn_800A4308(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFBFFFF);
    (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x2D4)) = (f32) 0.0f;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFFE) | 0x20);
}
