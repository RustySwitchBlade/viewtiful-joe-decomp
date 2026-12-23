#include "game.h"

void PSVECAdd(s32, s32, s32);
s32 fn_800C4C4C(void *);

void fn_800C6804(void *arg0) {
    s32 temp_r30;
    s32 temp_r3;

    temp_r3 = arg0 + 0x40;
    temp_r30 = arg0 + 0x58;
    PSVECAdd(temp_r3, temp_r30, temp_r3);
    PSVECAdd(temp_r30, arg0 + 0x64, temp_r30);
    (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)arg0 + 0x9C)));
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * (*(f32 *)((u8 *)arg0 + 0xC4)));
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
