#include "game.h"

/* A sprite object (fn_800C5228). */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);

/* Creates sprite `id` at x, y and returns it. */
Sprite *fn_80009314(s32 id, f32 x, f32 y, s32 parent)
{
    GameVec3 pos;
    Sprite *sprite;

    pos.x = x;
    pos.y = y;
    pos.z = 0.0f;
    sprite = fn_800C5228(id, 0, &pos, parent);
    if (sprite != 0 && x != 256.0f) {
        sprite->flagsD0 |= 0x20;
    }
    return sprite;
}
