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

/* Creates up to five sprites from a row of ids, stepping in x. An id of -1 is skipped. */
void fn_8011172C(Menu *menu)
{
    f32 step = 56.0f;
    f32 scale = 1.4f;
    s32 ids[15][5] = {
        {0xBD, 0x18, 0xBF, 0x17, 0x02},
        {0},
        {0},
        {0xBD, 0x18, 0xC1, 0xBF, 0x17},
        {0xBA, 0x18, 0x0B, 0xB2, 0x17},
        {0x0B, 0x02},
        {0xBD, 0x3F7, 0x17, 0xB6, 0xB4},
        {0xBE, 0x17, 0x0B, 0xB8, 0x02},
        {0},
        {0xBA, 0xC1, 0x18, 0x0B, 0xB2},
        {0x18, 0x0B, 0x02},
        {0},
        {0xBD, 0x18, 0x3F8, 0xBF, 0x18},
        {0x02},
    };
    GameVec3 position = {160.0f, 150.0f, 0.0f};
    s32 row = 0;
    s32 count = 5;
    Sprite *sprite;
    SpritePart *part;
    s16 i;

    position.x = 160.0f;
    for (i = 0; i < count; i++) {
        if (i > 0) {
            position.x += step;
        }
        if (ids[row][i] == 0xBF) {
            position.x += 16.0f;
        }
        if (ids[row][i] != -1) {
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
