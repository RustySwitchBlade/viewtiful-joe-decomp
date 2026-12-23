#include "game.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *out, const GameVec3 *b, s32 c);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_8012A688(s32 *out, s32 value, void *object, s32 arg3, s32 flags);
void fn_800FE8C0(GameEntity *entity, int a, int b);
s32 fn_800DE5C4(GameVec3 *point, void *matrix, GameVec3 *center, GameVec3 *rotation, GameVec3 *extent);
void fn_8018D940(GameEntity *entity, int a, int b);

/* Steps through state92, asking fn_800C513C for two objects in each of the first four states. Calls fn_8018D940 on
   lbl_802C6280 when its vector19C lies in a box placed on the entity, or, past state 2, in one offset by +/-100 in x. */
void fn_80086730(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameVec3 position;
    GameVec3 extent;
    GameVec3 center;
    GameVec3 rotation;
    GameWorldObject *object;

    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 3, 0);
        entity->flags8C &= ~4;
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, 0, &position, 0, 0);
        object = fn_800C513C(0x245, 1, &position);
        if (object) {
            object->value238 = 10.0f;
            object->flagsD0 |= 0x2000;
            object->position90.z = 2.2f;
        }
        object = fn_800C513C(0x247, 1, &position);
        if (object) {
            object->value238 = 10.0f;
            object->flagsD0 |= 0x2000;
            object->position90.z = 2.3f;
        }
        entity->objectFE0 = object;
        entity->valueA4 = 0.0f;
        entity->valueA8 = 0.0f;
        entity->state92++;
        break;
    case 1:
        entity->valueA8 += step;
        if (entity->valueA8 >= 9.0f) {
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, 0, &position, 0, 0);
            object = fn_800C513C(0x8246, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2004;
                object->value238 = 10.0f;
                object->position.z += 120.0f;
                object->position90.z = 2.2f;
            }
            object = fn_800C513C(0x8246, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2000;
                object->value238 = 10.0f;
                object->position.z -= 120.0f;
                object->position90.z = 2.2f;
            }
            entity->valueA8 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA8 += step;
        if (entity->valueA8 >= 6.0f) {
            fn_80129E1C(entity, 4, 0);
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, 0, &position, 0, 0);
            object = fn_800C513C(0x247, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2004;
                object->value238 = 10.0f;
                object->position.z += 60.0f;
                object->position90.z = 2.0f;
            }
            entity->objectFEC = object;
            object = fn_800C513C(0x247, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2000;
                object->value238 = 10.0f;
                object->position.z -= 60.0f;
                object->position90.z = 2.0f;
            }
            entity->objectFF0 = object;
            entity->valueA8 = 0.0f;
            entity->state92++;
        }
        break;
    case 3:
        entity->valueA8 += step;
        if (entity->valueA8 >= 6.0f) {
            fn_80129E1C(entity, 5, 0);
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, 0, &position, 0, 0);
            object = fn_800C513C(0x247, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2004;
                object->value238 = 10.0f;
                object->position.z += 120.0f;
                object->position90.z = 2.3f;
            }
            entity->objectFE4 = object;
            object = fn_800C513C(0x247, 1, &position);
            if (object) {
                object->flagsD0 |= 0x2000;
                object->value238 = 10.0f;
                object->position.z -= 120.0f;
                object->position90.z = 2.3f;
            }
            entity->objectFE8 = object;
            entity->valueA8 = 0.0f;
            entity->state92++;
        }
        /* fall through */
    case 4:
        fn_8012A688((s32 *)((u8 *)entity + 0xB34), 6, entity, 0, 0);
        break;
    }
    entity->valueA4 += step;
    if (entity->valueA4 >= 360.0f) {
        fn_80129E1C(entity, 7, 0);
        fn_800FE8C0(entity, 3, 0);
    }
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    center.x = 0.0f;
    center.y = 60.0f;
    center.z = 0.0f;
    extent.x = 90.0f;
    extent.y = 60.0f;
    extent.z = 40.0f;
    if (entity->state92 != 0 && fn_800DE5C4(&player->vector19C, entity, &center, &rotation, &extent)) {
        fn_8018D940(player, 0, 0);
    }
    if (entity->state92 > 2) {
        center.x = 100.0f;
        center.y = 60.0f;
        center.z = 0.0f;
        if (fn_800DE5C4(&player->vector19C, entity, &center, &rotation, &extent)) {
            fn_8018D940(player, 0, 0);
        }
        center.x = -100.0f;
        center.y = 60.0f;
        center.z = 0.0f;
        if (fn_800DE5C4(&player->vector19C, entity, &center, &rotation, &extent)) {
            fn_8018D940(player, 0, 0);
        }
    }
}
