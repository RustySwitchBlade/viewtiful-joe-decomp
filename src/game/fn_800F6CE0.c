#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_800F89C4(f32 (*m)[4], GameVec3 *rotation);
void PSMTXMultVec(f32 (*m)[4], GameVec3 *src, GameVec3 *dst);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_800F6CE0(GameEntity *entity)
{
    f32 mtx[3][4];
    GameVec3 offset;
    GameVec3 rotation;
    f32 dt = lbl_803381B0->value52484;
    GameEntity *owner = AT(GameEntity *, entity, 0x250);

    if (entity->valueA4 >= 1.0f) {
        AT(u32, entity, 0x17C) = (AT(u32, entity, 0x17C) | 0x80000000) & ~0x40000000;
    }
    entity->valueA4 += dt;
    entity->valueA8 += dt;
    if (entity->valueA8 >= 1.0f && owner != NULL) {
        fn_800EA618((u8 *)entity + 0x250, NULL, 0);
        entity->flags8C |= 0x40000;
        AT(u8, entity, 0x794) = AT(u8, owner, 0x794);
        entity->transform.rotation.x = owner->transform.rotation.x;
        entity->transform.rotation.y = owner->transform.rotation.y;
        entity->transform.rotation.z = owner->transform.rotation.z;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -30.0f;
        rotation = entity->transform.rotation;
        fn_800F89C4(mtx, &rotation);
        PSMTXMultVec(mtx, &offset, &offset);
        entity->transform.position.x = owner->transform.position.x + offset.x;
        entity->transform.position.y = owner->transform.position.y + offset.y;
        entity->transform.position.z = owner->transform.position.z + offset.z;
    }
    if (entity->valueA8 >= 2.0f) {
        fn_800FE8C0(entity, 2, 0);
    }
}
