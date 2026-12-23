/* fn_800C1AC0 creates the two objects of trail78C and objectFE4; fn_800C1B68 updates them. */
#include "game.h"

typedef struct TrailObject {
    u8 pad0[0x6C];
    s32 value6C;
} TrailObject;

/* The target of trail78C: points[0] is the newest end point. */
typedef struct {
    TrailObject *object0;
    TrailObject *object4;
    GameVec3 points[32];
} Trail;

typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

/* The entity fields used here, several of which game_entity.h does not name. */
typedef struct TrailEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 index9C;
    u8 pad9E[0x19C - 0x9E];
    GameVec3 vector19C;
    u8 pad1A8[0x78C - 0x1A8];
    Trail *trail78C;
    u8 pad790[0x795 - 0x790];
    s8 group795;
    u8 pad796[0x7AC - 0x796];
    GameVec3 position7AC;
    u8 pad7B8[0x7BC - 0x7B8];
    f32 value7BC;
    f32 value7C0;
    f32 value7C4;
    f32 value7C8;
    f32 value7CC;
    u8 pad7D0[0x9B4 - 0x7D0];
    s16 mode9B4;
    u8 pad9B6[0x9D4 - 0x9B6];
    f32 value9D4;
    f32 value9D8;
    f32 value9DC;
    u8 pad9E0[0x9E8 - 0x9E0];
    f32 value9E8;
    u8 pad9EC[0xFE4 - 0x9EC];
    GameWorldObject *objectFE4;
    u8 padFE8[0x1060 - 0xFE8];
    GameEntity *owner1060;
} TrailEntity;

TrailObject *fn_8019CB30(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
f64 fn_801B5398(f64);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
s32 fn_8012A0C4(u16, s32);
int fn_80129E1C(TrailEntity *entity, int sound, int b);
int fn_800DD9A0(TrailEntity *entity, const void *table);
TrailObject *fn_80009AB4(TrailObject *object, GameVec3 *first, GameVec3 *second, u32 value48,
                         u32 value4C, u32 value58, u32 value60, u32 value5C);
TrailObject *fn_80009B30(TrailObject *object, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d,
                         u32 value48, u32 value4C, u32 value50, u32 value54, u32 value60,
                         u32 value5C);

void fn_800C1AC0(TrailEntity *entity)
{
    Trail *trail;
    GameWorldObject *object;

    entity->mode9B4 = 0;
    trail = entity->trail78C;
    trail->object0 = fn_8019CB30();
    trail->object4 = fn_8019CB30();
    entity->flags8C = (entity->flags8C | 0x10100000) & ~4;
    entity->objectFE4 = object = fn_800C513C(0x296, 0, &entity->position7AC);
    if (object != NULL) {
        fn_800C52FC(object, 0, 0xF0, 0x10, 0, 1.0f, 2.0f, 0.0f, 0.0f);
    }
    entity->kind90 = 1;
}

/* Moves position7AC by state91 and state93: two rectangular paths in opposite directions, a z sweep with a
   sine in y, and a run along x that lowers index9C. Then adds the vector at 0x9D4 to the start point,
   takes position7AC as the end point, keeps its last 32 values, and passes the line and its newest and
   oldest points to the two objects of trail78C. */
void fn_800C1B68(TrailEntity *entity)
{
    Trail *trail = entity->trail78C;
    GameEntity *player = &lbl_802C6280;
    GameVec3 start = entity->owner1060->vector19C;
    u32 color = 0xF00C1700;
    GameVec3 end = { 0.0f, 0.0f, 0.0f };
    GameVec3 offset = { 0.0f, 0.0f, 0.0f };
    HitTable table = {
        -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 20.0f, 20.0f, 20.0f }, 0x4001, { 0, 0, 0xFE, 0 }, { 0xA, 0, 0, 0 }, 0
    };
    GameWorldObject *object = entity->objectFE4;
    f32 step = lbl_803381B0->value52484;
    f64 y;
    s16 i;

    if (object != NULL) {
        if (entity->state91 == 0) {
            object->flagsD0 |= 0x1000;
        } else {
            object->flagsD0 &= ~0x1000;
        }
    }
    if (entity->state91 != 0 && fn_8012A0C4(entity->group795, 0) == 0) {
        fn_80129E1C(entity, 0, 1);
    }
    switch (entity->state91) {
    case 0:
        break;
    case 1:
        switch (entity->state93) {
        case 0:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y = entity->value7C8;
            entity->position7AC.z += step * 7.0f;
            if (entity->position7AC.z >= entity->value7C0) {
                entity->position7AC.z = entity->value7C0;
                entity->state93 = 1;
            }
            break;
        case 1:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y += step * 6.0f;
            if (entity->position7AC.y >= entity->value7BC) {
                entity->position7AC.y = entity->value7BC;
                entity->state93 = 2;
            }
            break;
        case 2:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y = entity->value7BC;
            entity->position7AC.z -= step * 7.0f;
            if (entity->position7AC.z < entity->value7CC) {
                entity->position7AC.z = entity->value7CC;
                entity->state93 = 3;
            }
            break;
        case 3:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y -= step * 6.0f;
            if (entity->position7AC.y <= entity->value7C8) {
                entity->position7AC.y = entity->value7C8;
                entity->state93 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (entity->state93) {
        case 0:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y = entity->value7C8;
            entity->position7AC.z -= step * 7.0f;
            if (entity->position7AC.z <= entity->value7CC) {
                entity->position7AC.z = entity->value7CC;
                entity->state93 = 1;
            }
            break;
        case 1:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y += step * 6.0f;
            if (entity->position7AC.y >= entity->value7BC) {
                entity->position7AC.y = entity->value7BC;
                entity->state93 = 2;
            }
            break;
        case 2:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y = entity->value7BC;
            entity->position7AC.z += step * 7.0f;
            if (entity->position7AC.z > entity->value7C0) {
                entity->position7AC.z = entity->value7C0;
                entity->state93 = 3;
            }
            break;
        case 3:
            entity->position7AC.x = player->vector19C.x;
            entity->position7AC.y -= step * 6.0f;
            if (entity->position7AC.y <= entity->value7C8) {
                entity->position7AC.y = entity->value7C8;
                entity->state93 = 0;
            }
            break;
        }
        break;
    case 3:
        switch (entity->state93) {
        case 0:
            entity->position7AC.z += step * 3.0f;
            if (entity->position7AC.z > entity->value7C0) {
                entity->state93 = 1;
            }
            break;
        case 1:
            entity->position7AC.z -= step * 3.0f;
            if (entity->position7AC.z < entity->value7CC) {
                entity->state93 = 0;
            }
            break;
        }
        entity->value7BC += entity->value7C4 + 1.0f;
        if (entity->value7BC >= 360.0f) {
            entity->value7BC -= 360.0f;
        }
        y = entity->position7AC.y;
        entity->position7AC.y = y + fn_801B5398(entity->value7BC * GAME_PI / 180.0f) * entity->value7C8;
        break;
    case 4:
        switch (entity->state93) {
        case 0:
            entity->position7AC = player->vector19C;
            entity->state92 = 0;
            entity->position7AC.x += 500.0f;
            entity->state93++;
            break;
        case 1:
            if (entity->position7AC.x < -100.0f) {
                entity->index9C -= step * 12.0f;
            }
            entity->position7AC.x -= step * 8.0f;
            break;
        }
        if (entity->value9E8 < -200.0f || entity->index9C <= 0) {
            entity->index9C = 0;
            entity->state93 = 0;
        }
        break;
    }
    if (entity->state91 != 0) {
        if (object != NULL) {
            object->position = entity->position7AC;
            object->position.x -= 5.0f;
        }
        entity->index9C += 3;
        if (entity->index9C > 0xC0) {
            entity->index9C = 0xC0;
        }
        offset.x = entity->value9D4;
        offset.y = entity->value9D8;
        offset.z = entity->value9DC;
        PSVECAdd(&start, &offset, &start);
        end = entity->position7AC;
        table.offset = entity->position7AC;
        fn_800DD9A0(entity, &table);
        switch (entity->state92) {
        case 0:
            for (i = 31; i > 0; i--) {
                trail->points[i] = end;
            }
            trail->points[0] = end;
            entity->state92++;
            return;
        case 1:
            for (i = 31; i > 0; i--) {
                trail->points[i] = trail->points[i - 1];
            }
            trail->points[0] = end;
            break;
        }
        fn_80009AB4(trail->object0, &start, &end, color | entity->index9C, color | entity->index9C, 12, -1, -1);
        trail->object0->value6C = 1;
        fn_80009B30(trail->object4, &start, &trail->points[0], &start, &trail->points[31], color | entity->index9C,
                    color | entity->index9C, color, color, 0, -1);
        trail->object4->value6C = 1;
    }
}
