/* Swings the end point of a line by a sine of timer9D4 and stores the line at 0xA24 on every other call.
   Then takes the end point from vectorA3C, keeps its last 32 values, and passes the line and its newest
   and oldest points to the two objects of trail78C. */
#include "game.h"

/* The target of trail78C: points[0] is the newest end point. */
typedef struct {
    struct TrailObject *object0;
    struct TrailObject *object4;
    GameVec3 points[32];
} Trail;

typedef struct TrailObject {
    u8 pad0[0x6C];
    s32 value6C;
} TrailObject;

/* The entity fields used here, several of which game_entity.h does not name. */
typedef struct {
    u8 pad0[0x6C];
    f32 angle6C;
    u8 pad70[0x8C - 0x70];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 index9C;
    u8 pad9E[0x19C - 0x9E];
    GameVec3 vector19C;
    u8 pad1A8[0x78C - 0x1A8];
    Trail *trail78C;
    u8 pad790[0x795 - 0x790];
    s8 group795;
    u8 pad796[0x9B4 - 0x796];
    s16 mode9B4;
    u8 pad9B6[0x9D4 - 0x9B6];
    f32 timer9D4;
    f32 timer9D8;
    f32 value9DC;
    u8 pad9E0[0xA24 - 0x9E0];
    GameVec3 vectorA24;
    GameVec3 vectorA30;
    GameVec3 vectorA3C;
    s32 valueA48;
    u8 padA4C[0xB34 - 0xA4C];
    s32 handleB34;
    u8 padB38[0xFE0 - 0xB38];
    GameWorldObject *objectFE0;
    GameWorldObject *objectFE4;
} TrailEntity;

extern f32 lbl_80338150;

f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32 x);
f64 fn_801B5398(f64);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
s32 fn_8012A0C4(u16, s32);
void fn_8012A78C(s32 *handle);
void fn_8012A688(s32 *out, s32 value, void *object, s32 arg3, s32 flags);
s32 fn_80126AC0(u16 group, s32 id);
void fn_8012A7CC(s32 *handle, GameVec3 *position, s32 volume, s16 pan);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_800D31B8(GameVec3 *, s32);
TrailObject *fn_80009AB4(TrailObject *object, GameVec3 *first, GameVec3 *second, u32 value48,
                         u32 value4C, u32 value58, u32 value60, u32 value5C);
TrailObject *fn_80009B30(TrailObject *object, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d,
                         u32 value48, u32 value4C, u32 value50, u32 value54, u32 value60,
                         u32 value5C);
void fn_800DFE40(void *entity, GameVec3 *start, GameVec3 *end, s32);

void fn_800950B4(TrailEntity *entity)
{
    GameVec3 start;
    GameVec3 end;
    GameVec3 middle;
    GameMatrix matrix;
    GameVec3 offset;
    Trail *trail = entity->trail78C;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    f32 width = 1.0f;
    u32 color;
    u32 alpha;
    s16 level;
    s16 i;

    if (sqrtf(fn_800E90A4(&entity->vector19C, &player->vector19C)) >= 1200.0f) {
        entity->flags8C &= ~4;
        return;
    }
    color = 0xF00C1700;
    entity->flags8C |= 4;
    entity->value9DC = entity->timer9D4;
    entity->timer9D4 += lbl_80338150;
    if (entity->timer9D4 >= 360.0f) {
        entity->timer9D4 -= 360.0f;
    }
    start = entity->vector19C;
    end.x = 0.0f;
    end.y = -1000.0f;
    end.z = 0.0f;
    PSMTXRotRad(matrix, 'z', fn_801B5398(entity->timer9D4 * GAME_PI / 180.0f) * 0.4363323152065277);
    PSMTXMultVec(matrix, &end, &end);
    PSMTXRotRad(matrix, 'x', entity->angle6C);
    PSMTXMultVec(matrix, &end, &end);
    PSVECAdd(&entity->vector19C, &end, &end);

    if ((entity->value9DC < 95.0f && entity->timer9D4 >= 95.0f)
        || (entity->value9DC < 275.0f && entity->timer9D4 >= 275.0f)
        || !fn_8012A0C4(entity->group795, 0)) {
        fn_8012A78C(&entity->handleB34);
        fn_8012A688(&entity->handleB34, 0, entity, 0, 0);
    }
    fn_8012A7CC(&entity->handleB34, &entity->vector19C, 0, fn_80126AC0(entity->group795, 0));

    offset.x = 0.0f;
    offset.y = -20.0f;
    offset.z = 0.0f;
    PSMTXRotRad(matrix, 'x', entity->angle6C);
    PSMTXMultVec(matrix, &offset, &offset);
    PSVECAdd(&start, &offset, &start);
    PSVECAdd(&end, &offset, &end);

    entity->mode9B4++;
    if ((entity->mode9B4 & 1) == (entity->state95 & 1)) {
        entity->flags8C |= 0x1000000;
        entity->valueA48 = 12;
        entity->vectorA24 = start;
        entity->vectorA30 = end;
    } else {
        entity->flags8C &= ~0x1000000;
    }
    end = entity->vectorA3C;

    switch (entity->state91) {
    case 0:
        entity->objectFE0 = object = fn_800C513C(0x22D, 0, &start);
        if (object != NULL) {
            object->flagsD0 |= 0x1000;
            fn_800C52FC(object, 0, 0xF0, 0x10, 0, 1.0f, 1.5f, 0.0f, 0.0f);
        }
        entity->objectFE4 = object = fn_800C513C(0x296, 0, &end);
        if (object != NULL) {
            object->flagsD0 |= 0x1000;
            fn_800C52FC(object, 0, 0xF0, 0x10, 0, 1.0f, 2.0f, 0.0f, 0.0f);
        }
        entity->index9C = 0;
        entity->state91++;
        return;
    case 1:
        if (entity->index9C++ <= 2) {
            return;
        }
        for (i = 31; i > 0; i--) {
            trail->points[i] = end;
        }
        trail->points[0] = end;
        entity->state91++;
        break;
    case 2:
        for (i = 31; i > 0; i--) {
            trail->points[i] = trail->points[i - 1];
        }
        trail->points[0] = end;
        break;
    }

    if (entity->timer9D4 < 90.0f) {
        width = (entity->timer9D4 - 0.0f) / 90.0f;
        width = 1.0f - width;
    }
    if (entity->timer9D4 >= 90.0f && entity->timer9D4 < 180.0f) {
        width = (entity->timer9D4 - 90.0f) / 90.0f;
    }
    if (entity->timer9D4 >= 180.0f && entity->timer9D4 < 270.0f) {
        width = (entity->timer9D4 - 180.0f) / 90.0f;
        width = 1.0f - width;
    }
    if (entity->timer9D4 >= 270.0f && entity->timer9D4 < 360.0f) {
        width = (entity->timer9D4 - 270.0f) / 90.0f;
    }
    alpha = width * 192.0f;
    if (alpha == 0) {
        alpha = 1;
    }

    middle.x = (start.x + end.x) * 0.5f;
    middle.y = (start.y + end.y) * 0.5f;
    middle.z = (start.z + end.z) * 0.5f;
    level = fn_800D31B8(&middle, 1) - 1;
    if (level < 0) {
        level = 0;
    }
    fn_80009AB4(trail->object0, &start, &end, color | alpha, color | alpha, 3, -1, -1);
    trail->object0->value6C = 1;
    fn_80009B30(trail->object4, &start, &trail->points[0], &start, &trail->points[31], color | alpha,
                color | alpha, color, color, level, -1);
    trail->object4->value6C = 1;

    middle.x = (start.x + end.x) * 0.5f;
    middle.y = (start.y + end.y) * 0.5f;
    middle.z = (start.z + end.z) * 0.5f;
    level = fn_800D31B8(&middle, 1);
    object = entity->objectFE0;
    if (object != NULL) {
        object->flagsD0 &= ~0x1000;
        object->value226 = level;
        object->position = start;
        object->valueB4 = alpha;
    }
    object = entity->objectFE4;
    if (object != NULL) {
        object->flagsD0 &= ~0x1000;
        object->value226 = level;
        object->position = end;
        object->valueB4 = alpha;
    }
    if (width >= 0.5f) {
        fn_800DFE40(entity, &start, &end, 0);
    }
}
