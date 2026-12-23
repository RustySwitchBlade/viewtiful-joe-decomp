#include "game.h"

void *fn_8009F4E8(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_8014A658(void *arg0) {
    s32 temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_800F47C8(-1, 0x40007, 0xCD, 0, 1, 0x202, 0, -1.5707964f, 200.0f, 2520.0f, 3890.0f);
    if (temp_r3 != 0) {
        (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
    }
    temp_r3_2 = fn_8009F4E8(-1, 0x1016B707, 0x98, 3, 0xFF, 0x01004202, 0xFF, 0, 0.0f, 80.0f, 2440.0f, 4075.0f);
    if (temp_r3_2 != NULL) {
        (*(s32 *)((u8 *)arg0 + 0xE0)) = temp_r3_2;
        (*(f32 *)((u8 *)temp_r3_2 + 0xA8)) = (f32) 108.86198f;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
