#include "game.h"

f32 cosf(f32);
s32 fn_800C4C4C(s32);

void fn_800CB3A8(void *arg0) {
    void *temp_r30;

    temp_r30 = arg0 + 0x114;
    (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)arg0 + 0x9C)));
    if ((s32) (*(u8 *)((u8 *)arg0 + 0xA4)) == 1) {
        (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) + (2.0f * cosf((*(f32 *)((u8 *)temp_r30 + 0x8)))));
        (*(f32 *)((u8 *)temp_r30 + 0x8)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x8)) + 0.03f);
    }
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * (*(f32 *)((u8 *)arg0 + 0xC4)));
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
