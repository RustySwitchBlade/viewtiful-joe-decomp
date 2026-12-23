#include "game.h"

/* The part of a sprite at 0x114. */
typedef struct SpritePart {
    u8 pad0[0x14];
    f32 value14;
    u8 pad18[0x34 - 0x18];
    s16 value34;
    s16 value36;
    s16 value38;
    s16 value3A;
} SpritePart;

/* A sprite fn_800C5228 creates. */
typedef struct Sprite {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 valueA5;
    u8 padA6[0xAC - 0xA6];
    f32 valueAC;
    f32 valueB0;
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    SpritePart part114;
    u8 pad150[0x230 - 0x150];
    f32 value230;
    f32 value234;
} Sprite;

Sprite *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Creates three rows of four sprites. The rows start at their own positions; the sprites of a row
   share a random value7C and step in x. */
void fn_801118C4(void)
{
    s32 ids[4] = {0xB4, 0xC1, 0xB5, 0xB9};
    GameVec3 positions[3] = {
        {20.0f, 110.0f, 0.0f},
        {100.0f, 220.0f, 0.0f},
        {180.0f, 330.0f, 0.0f},
    };
    GameVec3 start = {48.0f, 0.0f, 0.0f};
    GameVec3 offset;
    s32 valuesB0[3] = {0, 0, 0};
    s32 valuesAC[3] = {255, 160, 0};
    Sprite *sprite;
    SpritePart *part;
    f32 step;
    f32 angle;
    s16 i;
    s16 j;

    for (i = 0; i < 3; i++) {
        angle = fn_8019D704() * 256.0f;
        step = i * 16 + 48;
        offset = start;
        for (j = 0; j < 4; j++) {
            positions[i].x += step;
            offset.x -= step;
            sprite = fn_800C5228(ids[j], 0x2A, &positions[i], (u16)(0x15 - j - i * 4));
            if (sprite != NULL) {
                part = &sprite->part114;
                sprite->value98 = 6.0f;
                part->value14 = i / 2 + 2.0f;
                sprite->valueB4 = 1.0f;
                sprite->valueB0 = valuesB0[i];
                sprite->valueAC = valuesAC[i];
                sprite->value230 = offset.x;
                sprite->value234 = offset.y;
                sprite->value7C = angle;
                part->value34 = 10;
                part->value36 = fn_8019D6A4() * 50.0f + (3 - i) * 10;
                part->value3A = i * 20;
                sprite->valueA5 = 4;
                sprite->flagsD0 |= 0x4000;
            }
        }
    }
}
