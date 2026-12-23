#include "game.h"

GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
GameWorldObject *fn_800C513C(s32 type, s32 b, GameVec3 *position);
void fn_800EA618(void *link, GameEntity *entity, int index);
int fn_80129E1C(GameEntity *entity, int sound, int b);

/* The fields of a GameWorldObject from 0x114 to 0x12B, which are written through a pointer. */
typedef struct {
    GameVec3 position;
    u32 valueC;
    u8 kind10;
    u8 state11;
    u8 state12;
    u8 state13;
    f32 value14;
} ObjectBlock114;

/* Creates two effect entities and two world objects of type 0x297 and links one of each to the entity
 * with index 8 and one of each with index 12. The world objects are kept in objectFE8 and objectFE4. */
void fn_80080E3C(GameEntity *entity) {
    GameVec3 position;
    GameEntity *effect;
    GameWorldObject *object;
    ObjectBlock114 *block;

    fn_80129E1C(entity, 0x27, 0);

    if (entity->state94 == 0x14) {
        effect = fn_800F47C8(-1, 7, 0x3A, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
    } else {
        effect = fn_800F47C8(-1, 7, 0x65, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
    }
    if (effect != NULL) {
        effect->transform.position.x = -15.0f;
        effect->transform.position.y = -10.0f;
        effect->transform.position.z = 5.0f;
        effect->valueA4 = -1.0f;
        effect->transform.rotation.z = 1.5707964f;
        fn_800EA618(&effect->unk250, entity, 8);
    }

    if (entity->state94 == 0x14) {
        effect = fn_800F47C8(-1, 7, 0x3A, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
    } else {
        effect = fn_800F47C8(-1, 7, 0x65, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
    }
    if (effect != NULL) {
        effect->transform.position.x = 15.0f;
        effect->transform.position.y = -10.0f;
        effect->transform.position.z = 5.0f;
        effect->valueA4 = 1.0f;
        effect->transform.rotation.z = 1.5707964f;
        fn_800EA618(&effect->unk250, entity, 12);
    }

    position.x = -15.0f;
    position.y = 10.0f;
    if (entity->transform.rotation.y <= 1.5707964f) {
        position.z = 15.0f;
    } else {
        position.z = -15.0f;
    }
    object = fn_800C513C(0x297, 0x15, &position);
    if (object != NULL) {
        object->value238 = 40.0f;
        object->value9C = 0.1f;
        object->flags10C = 0x1040100;
        fn_800EA618(&object->unk258, entity, 8);
        block = (ObjectBlock114 *)&object->vector114;
        block->position.x = position.x;
        block->position.y = position.y;
        block->position.z = position.z;
        block->valueC = 8;
        block->kind10 = entity->kind90;
        block->state11 = entity->state91;
        block->state12 = entity->state92;
        block->state13 = entity->state93;
        block->value14 = 2.7f;
    }
    entity->objectFE8 = object;

    position.x = 15.0f;
    position.y = 10.0f;
    if (entity->transform.rotation.y <= 1.5707964f) {
        position.z = 15.0f;
    } else {
        position.z = -15.0f;
    }
    object = fn_800C513C(0x297, 0x15, &position);
    if (object != NULL) {
        object->value238 = 40.0f;
        object->value9C = 0.1f;
        object->flags10C = 0x1040100;
        fn_800EA618(&object->unk258, entity, 12);
        block = (ObjectBlock114 *)&object->vector114;
        block->position.x = position.x;
        block->position.y = position.y;
        block->position.z = position.z;
        block->valueC = 12;
        block->kind10 = entity->kind90;
        block->state11 = entity->state91;
        block->state12 = entity->state92;
        block->state13 = entity->state93;
        block->value14 = 2.7f;
    }
    entity->objectFE4 = object;
}
