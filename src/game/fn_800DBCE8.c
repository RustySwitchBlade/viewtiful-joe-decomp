#include "game.h"

typedef struct HitList {
    GameWorldObject *objects[16];
    u32 tags[16];
    s16 count;
} HitList;

f32 fn_800E9F74(f32 value, int mode);
void fn_800DD228(GameEntity *entity, GameVec3 *position, s32 arg);
void fn_800DD4F4(s32 kind, GameEntity *entity);

void fn_800DBCE8(GameEntity *entity, GameEntity *other, GameWorldObject *object, u32 tag, GameVec3 *hit, s32 arg)
{
    HitList *hits;

    entity->flags174 |= 1;
    switch (other->state97) {
    case 1:
        entity->flags174 |= 2;
        break;
    case 3:
        entity->flags174 |= 4;
        break;
    case 4:
        entity->flags174 |= 8;
        break;
    default:
        entity->flags174 |= 0x10;
        break;
    }
    entity->transform.position.x += hit->x - object->position.x;
    entity->transform.position.z += hit->z - object->position.z;
    entity->transform.position.x = fn_800E9F74(entity->transform.position.x, 3);
    entity->transform.position.y = fn_800E9F74(entity->transform.position.y, 3);
    entity->transform.position.z = fn_800E9F74(entity->transform.position.z, 3);
    fn_800DD228(entity, &entity->transform.position, arg);
    hits = (HitList *)((u8 *)entity + 0x6EC);
    hits->objects[hits->count] = object;
    hits->tags[hits->count] = tag;
    if (++hits->count > 15) {
        hits->count = 15;
    }
    fn_800DD4F4(4, entity);
}
