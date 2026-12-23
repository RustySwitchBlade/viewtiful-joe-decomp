#include "game.h"
#include "game_entity.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8);

/* Spawns the object (kinds 0 and 1) or the eight objects (kind 2) near the entity and records the entity as owner.
   arg2 is not read. */
void fn_8004E598(GameEntity *entity, int kind, int arg2)
{
    GameVec3 position;
    GameEntity *child;
    u32 i;

    switch (kind) {
    case 0:
        position.x = 0.0f;
        position.y = 95.0f;
        position.z = entity->transform.rotation.y > 0.0f ? 140.0f : -140.0f;
        fn_80129E1C(entity, 0xB, 0);
        PSVECAdd(&position, &entity->transform.position, &position);
        child = fn_8009F4E8(-1, 0x9AB007, 0xB9, 7, 0xFF, 0x202, entity->transform.rotation.y,
                            position.x, position.y, position.z, entity->value831, entity->group794);
        if (child != NULL) {
            child->angle2EC = entity->transform.rotation.y + 3.1415927f;
            while (child->angle2EC >= 3.1415927f) {
                child->angle2EC -= 6.2831855f;
            }
            while (child->angle2EC <= -3.1415927f) {
                child->angle2EC += 6.2831855f;
            }
            child->value7EC = -0.0f;
            child->timer9D4 = entity->transform.rotation.y > 0.0f ? 15.0f : -15.0f;
            child->owner7A4 = entity;
        }
        break;
    case 1:
        child = fn_800F47C8(-1, 0x40007, 0xD5, 0, 0xFF, 0x202, entity->transform.rotation.y,
                            entity->transform.position.x, entity->transform.position.y,
                            entity->transform.position.z, entity->group794);
        if (child != NULL) {
            child->angle2EC = child->transform.rotation.y + 3.1415927f;
            while (child->angle2EC >= 3.1415927f) {
                child->angle2EC -= 6.2831855f;
            }
            while (child->angle2EC <= -3.1415927f) {
                child->angle2EC += 6.2831855f;
            }
            child->transform.position.y += 130.0f;
            child->transform.position.z += entity->transform.rotation.y < 1.5707964f ? 240.0f : -240.0f;
            child->offset268.z = entity->transform.rotation.y < 1.5707964f ? 20.0f : -20.0f;
            child->owner7A4 = entity;
        }
        break;
    case 2:
        position.x = 0.0f;
        position.y = 300.0f;
        position.z = 0.0f;
        fn_80129E1C(entity, 0xB, 0);
        PSVECAdd(&position, &entity->transform.position, &position);
        i = 8;
        while (i-- > 0) {
            child = fn_8009F4E8(-1, 0x9AB007, 0xB9, 8, 0xFF, 0x202, entity->transform.rotation.y,
                                position.x, position.y, position.z, entity->value831, entity->group794);
            if (child != NULL) {
                child->angle2EC = entity->transform.rotation.y + 3.1415927f;
                while (child->angle2EC >= 3.1415927f) {
                    child->angle2EC -= 6.2831855f;
                }
                while (child->angle2EC <= -3.1415927f) {
                    child->angle2EC += 6.2831855f;
                }
                child->value7EC = -0.0f;
                child->owner7A4 = entity;
                child->index9C = i;
                child->valueA8 = (s32)i * 2.0f;
            }
        }
        break;
    }
}
