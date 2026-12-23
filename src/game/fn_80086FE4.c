#include "game.h"
#include "game_entity.h"

typedef struct {
    s32 id;
    GameVec3 offset;
    GameVec3 rotation;
    f32 width;
    f32 height;
    s32 value24;
    s32 value28;
    u8 value2C;
    s8 group2D;
    s8 part2E;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} HitDesc;

void fn_800A3E34(GameEntity *entity, s32, s32, s32, s32, s32);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800DD9A0(GameEntity *entity, void *desc);
void fn_801A8ABC(GameEntity *entity, GameVec3 *vector324, GameVec3 *vector330);

void fn_80086FE4(GameEntity *entity) {
    GameVec3 vector324;
    GameVec3 vector330;
    HitDesc hits[3] = {
        { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 100.0f, 500.0f, 0, 15, 1, 3, -1, 0, 10, { 0, 0, 0 }, 0 },
        { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 100.0f, 500.0f, 0, 15, 1, 4, -1, 0, 10, { 0, 0, 0 }, 0 },
        { -1, { 0.0f, -65.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 200.0f, 470.0f, 0, 15, 1, 4, -1, 0, 10, { 0, 0, 0 }, 0 },
    };
    GameWorldObject *object;

    fn_800DD9A0(entity, &hits[0]);
    fn_800DD9A0(entity, &hits[1]);
    fn_800DD9A0(entity, &hits[2]);
    entity->flags8C |= 0x10110050;
    entity->flags8C &= ~0x700;
    fn_800A3E34(entity, 30000, 1, 0, 0, 0);
    if (entity->state95 == 1) {
        object = fn_800C503C(0x125, 0, entity->value84, 0);
        if (object != NULL) {
            *(GameWorldObject **)((u8 *)entity + 0xFB8) = object;
            object->flagsD0 |= 0x4000;
            object->position.y = -640.0f;
            object->valueD4 = -1;
            object->vector74.z = 3.1415927f;
            object->position90.z = 1.0f;
            object->flagsD0 |= 0x100000;
            object->flags10C = 0x02000007;
            object->valueB4 = 128.0f;
        }
    }
    vector324.x = 0.0f;
    vector324.y = 0.0f;
    vector324.z = 0.0f;
    vector330.x = 300.0f;
    vector330.y = 500.0f;
    vector330.z = 300.0f;
    fn_801A8ABC(entity, &vector324, &vector330);
    entity->kind90++;
}
