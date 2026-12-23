#include "game.h"

void *fn_800F47C8(f32, s32, s32, s32, s32, s32, f32, f32, f32, s32, u8);
void fn_8012A0E4(s32, s32);

void fn_80115A5C(void) {
    void *temp_r3;

    fn_8012A0E4(0, 1);
    temp_r3 = fn_800F47C8(0.0f, -1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 385.0f, 2595.0f, 0x202, 0);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0xA4)) = (f32) 22.0f;
        (*(f32 *)((u8 *)temp_r3 + 0xA8)) = (f32) 60.0f;
    }
}
