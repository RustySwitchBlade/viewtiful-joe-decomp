#include "game.h"


void fn_80003568(void) {
    Game *game = lbl_803381B0;
    (*(f32 *)((u8 *)game + 0x1BA4)) = (f32) 0.0f;
    game->flagsA78 &= 0xFF7FFFFF;
    game->value1BA8 = 0.0f;
    (*(f32 *)((u8 *)game + 0x1BAC)) = (f32) 0.0f;
    (*(f32 *)((u8 *)game + 0x1BB0)) = (f32) 0.0f;
    game->value1BB4 = 0.0f;
    (*(f32 *)((u8 *)game + 0x1BB8)) = (f32) 0.0f;
    game->value1BBC = 0.0f;
    (*(f32 *)((u8 *)game + 0x1BC0)) = (f32) 0.0f;
    (*(f32 *)((u8 *)game + 0x1BC4)) = (f32) 0.0f;
    game->value1BC8 = 0.0f;
    game->out = 0.0f;
}
