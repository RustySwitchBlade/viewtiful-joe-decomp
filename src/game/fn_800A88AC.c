#include "game.h"

void fn_80129E1C(s32, s32, s32);

void fn_800A88AC(void *arg0) {
    if ((*(f32 *)((u8 *)arg0 + 0xA4)) > 60.0f) {
        (*(f32 *)((u8 *)arg0 + 0x268)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x26C)) = (f32) 20.0f;
        (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) 0.0f;
        fn_80129E1C(arg0, 0x2E, 1);
        (*(u8 *)((u8 *)arg0 + 0x93)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
}
