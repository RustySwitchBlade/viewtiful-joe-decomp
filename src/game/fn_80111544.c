#include "game.h"

/* The part of a sprite at 0x114. */
typedef struct SpritePart {
    u8 pad0[0x14];
    f32 value14;
} SpritePart;

/* A sprite fn_800C5228 creates. */
typedef struct Sprite {
    u8 pad0[0xAC];
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0x114 - 0xB4];
    SpritePart part114;
} Sprite;

typedef struct Menu {
    u8 pad0[0xD8];
    Sprite *spritesD8[32];
} Menu;

Sprite *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_80111C04(Sprite *sprite);

/* Creates up to ten sprites from a row of ids, stepping in x. An id of -1 is skipped; 0xFFFF0000 creates nothing
   and moves the position back in x and on in y. */
void fn_80111544(Menu *menu)
{
    f32 step = 40.0f;
    f32 scale = 1.4f;
    s32 ids[10][10] = {
        {0xB5, 0x0B, 0xB3, -1, 0x18, 0xBA, 0x18, 0xB6, 0xB8, 0x02},
        {0},
        {0xB4, 0xB7, 0xB8, 0xB5, 0xB6, 0xB8, 0xC1, 0x17, 0x0B, 0x02},
        {0},
        {0x17, 0x0B, 0xB8, 0x17, 0xC1, 0xB5, 0xFFFF0000, 0xBF, 0x17, 0x0B},
        {0xBD, 0xC1, 0xB4, 0xBE, 0x17, 0xB8, 0x02},
    };
    GameVec3 position = {0.0f, 150.0f, 0.0f};
    s32 row = 0;
    s32 count = 10;
    Sprite *sprite;
    SpritePart *part;
    s16 i;

    position.x = 80.0f;
    for (i = 0; i < count; i++) {
        if (i > 0) {
            position.x += step;
        }
        if (ids[row][i] == 0xBA) {
            position.x += 16.0f;
        }
        if (ids[row][i] != -1) {
            if (ids[row][i] == 0xFFFF0000) {
                position.x -= step * 6.0f;
                position.y += 65.0f;
            } else {
                sprite = fn_800C5228(ids[row][i], 0x2A, &position, (u16)(0x15 - i));
                if (sprite != NULL) {
                    part = &sprite->part114;
                    sprite->valueAC = 32.0f;
                    sprite->valueB0 = 32.0f;
                    fn_80111C04(sprite);
                    part->value14 = scale;
                    menu->spritesD8[i] = sprite;
                }
            }
        }
    }
}
