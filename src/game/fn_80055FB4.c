#include "game.h"

void fn_801208B0(s32);

void fn_80055FB4(void *arg0) {
    s32 temp_r30;

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x800));
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 1.35f;
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 1.35f;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 1.35f;
    if (temp_r30 == 0) {
        fn_801208B0(0);
        (*(s32 *)((u8 *)arg0 + 0x800)) = temp_r30;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
}
