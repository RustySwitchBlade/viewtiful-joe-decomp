#include "game.h"

/* The object fn_800C5228 returns; only the fields set here are named. */
typedef struct {
    u8 pad0[0xCA];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x22C - 0xD4];
    u32 flags22C;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800C52FC(Sprite *, u32, s32, s32, s32, f32, f32, f32, f32);

/* Places sprite id at x, y and passes scale on to fn_800C52FC. Returns the sprite, or NULL if there is none. */
Sprite *fn_800D6CE4(s32 x, s32 y, s32 a, f32 scale, s32 id) {
    GameVec3 pos;
    Sprite *sprite;

    pos.x = x;
    pos.y = y;
    pos.z = 0.0f;
    sprite = fn_800C5228(id, 0x22, &pos, 3);
    if (sprite != NULL) {
        sprite->flags22C |= 0x40000;
        sprite->flagsD0 |= 0x20;
        sprite->valueCA = a;
        fn_800C52FC(sprite, 0, 0xFE, 0x10, 0, 1.0f, scale, 0.0f, 0.0f);
    }
    return sprite;
}
