#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[0x60 - 0x28];
} Area;

typedef struct Body {
    u8 pad0[0x97];
    u8 state97;
    u8 pad98[0x19C - 0x98];
    GameVec3 position19C;
    GameVec3 rotation1A8;
    u8 pad1B4[0x5E4 - 0x1B4];
    u32 flags5E4;
} Body;

void PSMTXRotRad(f32 (*matrix)[4], char axis, f32 angle);
void PSMTXMultVec(f32 (*matrix)[4], GameVec3 *in, GameVec3 *out);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 sqrtf(f32 value);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
void fn_800DF928(void);
s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DBE2C(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, GameVec3 *hit, void **object,
                u32 **face, u32 flags);

/*
 * Tests with fn_800DBE2C the segment from a point beside the entity to the entity's position at 0x19C; the point is
 * that position plus the offset turned by the entity's y angle. Stores the distance from the position to the hit and
 * the first word of the face hit, or zeros, and returns whether something was hit. With mask & 4 a copy of the
 * entity's area with zero center, rotation and extent is used.
 */
s32 fn_800DCFA8(Body *entity, GameVec3 *offset, f32 *distance, u32 *value, s32 refresh, s32 mask)
{
    Area point;
    GameVec3 to;
    GameVec3 hit;
    f32 m[3][4];
    s16 count;
    Area *areas;
    void *object;
    u32 *face;

    PSMTXRotRad(m, 'y', entity->rotation1A8.y);
    PSMTXMultVec(m, offset, &to);
    PSVECAdd(&to, &entity->position19C, &to);
    if (refresh == 0) {
        fn_800DF928();
    }
    fn_800DDBAC(3, entity, &areas, &count);
    if (mask & 4) {
        count = 1;
        point = *areas;
        areas = &point;
        point.center.x = 0.0f;
        point.center.y = 0.0f;
        point.center.z = 0.0f;
        point.rotation.x = 0.0f;
        point.rotation.y = 0.0f;
        point.rotation.z = 0.0f;
        point.extent.x = 0.0f;
        point.extent.y = 0.0f;
        point.extent.z = 0.0f;
    }
    if (fn_800DBE2C(entity->state97, &to, &entity->position19C, areas, 0xFF000000, &hit, &object, &face,
                    entity->flags5E4) != 0) {
        *distance = sqrtf(fn_800E90A4(&entity->position19C, &hit));
        *value = *face;
        return 1;
    }
    *distance = 0.0f;
    *value = 0;
    return 0;
}
