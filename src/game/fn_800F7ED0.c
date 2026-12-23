#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    u8 pad10[0x20 - 0x10];
    f32 height;
} Area;

typedef struct FloorWork {
    u8 pad0[0x52424];
    f32 floor;
} FloorWork;

typedef void (*EntityHandler)(GameEntity *entity);

extern f32 lbl_80338214;
extern EntityHandler lbl_802262C4[];
s32 fn_800DDBAC(s32 kind, GameEntity *entity, Area **areas, s16 *count);

void fn_800F7ED0(GameEntity *entity)
{
    Area *areas;
    s16 count;
    f32 limit;

    lbl_80338214 = lbl_803381B0->value52484;
    fn_800DDBAC(3, entity, &areas, &count);
    entity->timerAC -= lbl_80338214 * 1.8f;
    if (entity->timerAC < -20.0f) {
        entity->timerAC = -20.0f;
    }
    entity->transform.position.y = entity->timerAC * lbl_80338214 + entity->transform.position.y;
    if (entity->transform.position.y > entity->limit2E0) {
        entity->transform.position.y = entity->limit2E0;
    }
    if (*(u32 *)((u8 *)entity + 0x804) & 0x40000000) {
        if (entity->transform.position.y <= ((FloorWork *)lbl_803381B0)->floor) {
            entity->transform.position.y = ((FloorWork *)lbl_803381B0)->floor;
            entity->timerAC = 0.0f;
        }
    }
    limit = entity->referenceY - (areas->center.y - areas->height);
    if (entity->transform.position.y <= limit) {
        entity->transform.position.y = limit;
        entity->timerAC = 0.0f;
    }
    lbl_802262C4[entity->kind90](entity);
}
