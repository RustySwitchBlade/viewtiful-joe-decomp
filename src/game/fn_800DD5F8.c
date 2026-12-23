#include "game.h"
#include "game_entity.h"

/* The arguments an area is made from. */
typedef struct AreaInit {
    s32 index;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    s32 value28;
    s8 shape;
    s8 kind;
    s8 mode;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} AreaInit;

typedef struct Area {
    s32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    GameEntity *entity; /* fn_800EA618 sets this and the next two */
    f32 (*matrix)[4];
    s32 matrixMode;
    u8 pad34[4];
    s32 value38;
    s8 shape;
    s8 kind;
    u8 value3E;
    u8 value3F;
    GameVec3 position;
    GameVec3 previous;
    s32 value58;
    s32 value5C;
} Area;

void *memset();

/* Fills the area init->index, or the first unused one if that is -1, from init. The extent is scaled by the entity's
 * scale if flag 0x2000 is set. Returns NULL if there is no unused area. */
Area *fn_800DD5F8(GameEntity *entity, Area *areas, s32 count, AreaInit *init, s32 owner)
{
    GameVec3 scale;
    Area *area;
    s16 i;

    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    if (entity != NULL && (entity->flags178 & 0x2000)) {
        scale.x = entity->value78;
        scale.y = entity->value7C;
        scale.z = entity->scale80;
    }
    if (init->index == -1) {
        for (i = 0; i < count; i++) {
            if (!(areas[i].flags & 1)) {
                break;
            }
        }
        if (i >= count) {
            return NULL;
        }
    } else {
        i = init->index;
    }
    area = &areas[i];
    memset(area, 0, sizeof(Area));
    areas[i].flags = 1;
    if (owner == 1) {
        area->value58 = 1;
    } else {
        area->value58 = 2;
    }
    area->value38 = init->value28;
    area->kind = init->kind;
    area->shape = init->shape;
    area->center.x = init->center.x;
    area->center.y = init->center.y;
    area->center.z = init->center.z;
    area->rotation.x = init->rotation.x;
    area->rotation.y = init->rotation.y;
    area->rotation.z = init->rotation.z;
    area->value5C = init->value34;
    switch (init->shape) {
    case 0:
        area->extent.x = init->extent.x * scale.x;
        area->extent.y = init->extent.x * scale.y;
        area->extent.z = init->extent.x * scale.z;
        break;
    case 1:
        area->extent.x = init->extent.x * scale.x;
        area->extent.y = init->extent.y * scale.y;
        area->extent.z = init->extent.x * scale.z;
        break;
    default:
        area->extent.x = init->extent.x * scale.x;
        area->extent.y = init->extent.y * scale.y;
        area->extent.z = init->extent.z * scale.z;
        break;
    }
    area->value3E = init->value2F;
    area->value3F = init->value30;
    area->position = area->center;
    area->previous = area->position;
    return area;
}
