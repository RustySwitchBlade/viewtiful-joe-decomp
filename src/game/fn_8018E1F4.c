#include "game.h"
#include "game_entity.h"

/* A hit description, as fn_800DD9A0 and fn_800DDB4C read it. */
typedef struct HitDef {
    s32 value0;
    GameVec3 position;
    GameVec3 rotation;
    f32 radius;
    f32 value20;
    f32 value24;
    u32 flags28;
    s8 value2C;
    s8 value2D;
    s8 value2E;
    s8 value2F;
    s8 value30;
    u32 flags34;
} HitDef;

/* A node of the list at GameEntity::value84, linked through 0x84. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The hit object the two calls return. */
typedef struct Hit {
    u8 pad0[0x34];
    GameEntity *owner34;
} Hit;

GameEntity *fn_8009F844(s32);
Hit *fn_800DD9A0(GameEntity *, HitDef *);
Hit *fn_800DDB4C(GameEntity *, HitDef *);

/* Fills one of three hit descriptions with the position of the entity's first model node and starts it from the
   active entity whose state94 is 0xC5; the new hit is given `entity` as its owner34. */
void fn_8018E1F4(GameEntity *entity, s32 which) {
    HitDef hit;
    HitDef hit1 = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 100.0f, 0.0f, 0.0f, 0x801, 0, 0, -2, 0, 10, 0x804 };
    HitDef hit2 = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 100.0f, 0.0f, 0.0f, 0x801, 0, 0, -2, 0, 20, 0x804 };
    HitDef hit3 = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 100.0f, 0.0f, 0.0f, 0x80000801, 0, 0, -2, 0, 10, 0x804 };
    GameEntity *source;
    Hit *result;

    source = fn_8009F844(0xC5);
    if (source != NULL && which != 0) {
        if (which == 1) {
            hit = hit1;
        }
        if (which == 2) {
            hit = hit2;
        }
        if (which == 3) {
            hit = hit3;
        }
        hit.position = ((ModelNode *)entity->value84)->positionA0;
        if (entity->state97 == 1) {
            result = fn_800DD9A0(source, &hit);
            if (result != NULL) {
                result->owner34 = entity;
            }
        }
        if (entity->state97 == 3) {
            result = fn_800DDB4C(source, &hit);
            if (result != NULL) {
                result->owner34 = entity;
            }
        }
    }
}
