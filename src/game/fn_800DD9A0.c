#include "game.h"
#include "game_entity.h"

typedef f32 Mtx34[3][4];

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

s32 fn_800DDBAC(s32 kind, GameEntity *entity, Area **areas, s16 *count);
Area *fn_800DD5F8(GameEntity *entity, Area *areas, s32 count, AreaInit *init, s32 owner);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);

/* Fills an area of the entity from init and transforms its center by the matrix fn_800EA618 picks. Returns NULL if no
 * area was filled. */
Area *fn_800DD9A0(GameEntity *entity, AreaInit *init)
{
    Area *areas;
    s16 count;
    Area *area;

    fn_800DDBAC(init->kind, entity, &areas, &count);
    if (init->kind == 1 && entity->mode15B != 0) {
        return NULL;
    }
    area = fn_800DD5F8(entity, areas, count, init, entity->state97);
    if (area == NULL) {
        return NULL;
    }
    fn_800EA618(&area->entity, entity, init->mode);
    PSMTXMultVec(area->matrix, &area->center, &area->position);
    area->previous = area->position;
    if (entity->state97 != 1 && (area->value38 & 2)) {
        area->matrixMode = -2;
        area->value3E = 0xFF;
    }
    return area;
}
