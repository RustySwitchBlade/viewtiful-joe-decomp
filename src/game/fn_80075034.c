#include "game.h"

void fn_80075098(s32);

void fn_80075034(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x4E20;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    fn_80075098(arg0);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
