#include "game.h"

void fn_800FE8C0(s32, s32, s32);

s32 fn_80071E88(void *arg0) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f13;

    temp_f12 = (*(f32 *)((u8 *)arg0 + 0x64));
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 80.0f;
    if (temp_f12 > temp_f13) {
    temp_f0 = (*(f32 *)((u8 *)arg0 + 0x26C)) + 0.8f;
    (*(f32 *)((u8 *)arg0 + 0x26C)) = temp_f0;
    (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (temp_f12 - temp_f0);
    return 0;
    } else {
        (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f13;
        (*(f32 *)((u8 *)arg0 + 0x26C)) = (f32) 0.0f;
        fn_800FE8C0(arg0, 3, 0);
        return 1;
    }
}
