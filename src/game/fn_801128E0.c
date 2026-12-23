#include "game.h"

/* The part of a sprite at 0x114. */
typedef struct {
    u8 pad0[0xC];
    GameVec3 vectorC;
    u8 pad18[0x24 - 0x18];
    s16 value24;
    s16 value26;
} SpritePart;

/* A sprite fn_800C5228 creates. */
typedef struct {
    u8 pad0[0x58];
    f32 value58;
    u8 pad5C[0x7C - 0x5C];
    f32 value7C;
    u8 pad80[0x90 - 0x80];
    f32 value90;
    f32 value94;
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 valueA5;
    u8 padA6[0xA8 - 0xA6];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    SpritePart part114;
    u8 pad13C[0x230 - 0x13C];
    f32 value230;
} Sprite;

Sprite *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);

/* Creates sprite ID at position and stores vector and VALUE24 in it. */
#define ADD_SPRITE(ID, VALUE24)                     \
    sprite = fn_800C5228(ID, 0x23, &position, 3);   \
    if (sprite != NULL) {                           \
        sprite->part114.vectorC = vector;           \
        sprite->part114.value24 = VALUE24;          \
        sprite->value58 = 20.0f;                    \
        sprite->value98 = 2.0f;                     \
    }

/* Creates two rows of sprites, whose position and vector step in x, and then three more
   sprites with their own fields set. */
void fn_801128E0(void)
{
    GameVec3 position = {-230.0f, 300.0f, 0.0f};
    GameVec3 vector = {15.0f, 300.0f, 0.0f};
    Sprite *sprite;
    SpritePart *part;

    lbl_803381B0->flagsA8C &= ~0x00800000;

    ADD_SPRITE(0xB, 0)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0x17, 5)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0x18, 10)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB2, 15)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB3, 20)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB9, 25)

    position.x = -256.0f;
    position.y = 370.0f;
    vector.x = -5.0f;
    vector.y = 370.0f;
    ADD_SPRITE(0x18, 50)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB4, 55)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB5, 60)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB6, 65)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB7, 70)

    position.x += 40.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB8, 75)

    position.x += 30.0f;
    vector.x += 40.0f;
    ADD_SPRITE(0xB9, 80)

    position.x = -256.0f;
    position.y = 170.0f;
    vector.x = 20.0f;
    vector.y = 190.0f;
    sprite = fn_800C5228(0, 0x23, &position, 3);
    if (sprite != NULL) {
        sprite->part114.vectorC = vector;
        part = &sprite->part114;
        part->value24 = 0;
        part->value26 = 100;
        sprite->value90 = 2.2f;
        sprite->value94 = 1.3f;
        sprite->flagsD0 |= 0x4000;
        sprite->value7C = 3736.0f;
        sprite->value230 = -256.0f;
        sprite->value58 = 20.0f;
        sprite->valueA5 = 2;
    }

    position.x = -256.0f;
    position.y = 226.0f;
    vector.x = 50.0f;
    vector.y = 256.0f;
    sprite = fn_800C5228(0, 0x23, &position, 3);
    if (sprite != NULL) {
        sprite->part114.vectorC = vector;
        sprite->part114.value24 = 0;
        sprite->value90 = 2.0f;
        sprite->value94 = 1.3f;
        sprite->flagsD0 |= 0x4000;
        sprite->value7C = 2048.0f;
        sprite->value58 = 20.0f;
        sprite->valueA5 = 1;
    }

    position.x = -296.0f;
    position.y = 340.0f;
    sprite = fn_800C5228(4, 0x23, &position, 3);
    if (sprite != NULL) {
        vector.x = 10.0f;
        sprite->part114.vectorC = vector;
        sprite->part114.value24 = 0;
        sprite->value10C = 0x01040500;
        sprite->valueA8 = 48.0f;
        sprite->valueAC = 48.0f;
        sprite->valueB0 = 48.0f;
        sprite->valueB4 = 128.0f;
        sprite->value90 = sprite->value94 = 10.0f;
        sprite->value58 = 20.0f;
        sprite->valueA5 = 1;
    }
}
