#include "game.h"

typedef struct Puff {
    u8 pad0[0xD0];
    u32 flags;
} Puff;

typedef struct {
    u32 flags;
    f32 x;
    f32 y;
} Overlay8248;

extern Overlay8248 *lbl_80338248;

Puff *fn_800D2FE4(s32 id, s32 x, s32 y, s32 z, f32 scale, s16 tag, f32 rotation, f32 speed);

void fn_8013F12C(void)
{
    Game *game;
    Overlay8248 *overlay;
    Puff *puff;

    puff = fn_800D2FE4(0x109, -9, 0x325, -0x7D, 7.0f, 0, 0.0f, 0.0f);
    puff->flags |= 0x8000;
    puff = fn_800D2FE4(0x128, -0x11, 0x325, -0x7D, 4.0f, 0, 0.0f, 0.0f);
    puff->flags |= 0x8000;
    puff = fn_800D2FE4(0x128, -0x15, 0x31B, -0x7D, 4.0f, 0, 0.0f, 0.0f);
    puff->flags |= 0x8000;
    game = lbl_803381B0;
    overlay = lbl_80338248;
    game->flagsA98 |= 0x500;
    overlay->flags |= 1;
    overlay->x = game->viewportWidth >> 1;
    overlay->y = game->viewportHeight >> 1;
}
