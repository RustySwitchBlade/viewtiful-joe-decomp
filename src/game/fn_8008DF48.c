#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8008DF48(void *arg0) {
    Game *game = lbl_803381B0;
    s32 temp_r9;

    (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) 70.0f;
    temp_r9 = game->flagsAAC & 0x08000000;
    if (temp_r9 != 0) {
        fn_800FE8C0(arg0, 3, 0);
    }
}
