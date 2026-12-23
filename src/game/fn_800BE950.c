#include "game.h"
#include "game_entity.h"

/* The fields of fn_800C513C's object that are set here. */
typedef struct SpawnedObject {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x88 - 0x64];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    u8 pad9C[0xC4 - 0x9C];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
    u8 pad110[0x222 - 0x110];
    u16 type222;
    u8 pad224[0x248 - 0x224];
    u32 flags248;
    u8 group24C;
} SpawnedObject;

/* The entity's fields used here; 0xFB8 and 0x1060 are arrays. */
typedef struct OwnerEntity {
    GameTransform transform;
    f32 value78;
    u8 pad7C[0x8C - 0x7C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x94 - 0x92];
    u8 state94;
    u8 pad95[0xA4 - 0x95];
    f32 valueA4;
    u8 padA8[0x794 - 0xA8];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x9BA - 0x7AC];
    s16 count9BA;
    u8 pad9BC[0xFB8 - 0x9BC];
    SpawnedObject *objectsFB8[10];
    u8 padFE0[0x1060 - 0xFE0];
    GameEntity *parts1060[8];
} OwnerEntity;

SpawnedObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_80129E1C(OwnerEntity *, int, int);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);
void fn_800BE638(OwnerEntity *, GameEntity *);

/* State 0 creates four objects 200 lower in x than the entity, stores them at 0xFB8 and starts valueA4 at 120. State 1
 * passes each part to fn_800BE638 and counts valueA4 down. It ends when valueA4 is below 0, or when the first object's
 * type is not 0x36E while the slot numbered count9BA is filled. */
void fn_800BE950(OwnerEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    s32 type = 0x36E;
    GameVec3 offsets[4] = {
        { 0.0f, 1.0f, -2.0f },
        { 0.0f, -2.0f, 0.5f },
        { 0.0f, 2.0f, 0.5f },
        { 0.0f, 0.5f, 1.0f },
    };
    s16 i;

    switch (entity->state91) {
    case 0:
        entity->flags8C &= ~4;
        for (i = 0; i <= 3; i++) {
            SpawnedObject *object;

            if (entity->state94 == 0xCF) {
                type = 0x36E;
            }
            if (entity->state94 == 0xD0) {
                type = 0x376;
            }
            if (entity->state94 == 0xD8) {
                type = 0x398;
            }
            object = fn_800C513C(type + i, 2, &entity->transform.position);
            if (object != NULL) {
                object->flags10C = 0x1040100;
                object->position.x -= 200.0f;
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                if (i == 0) {
                    object->value88 = 0.00087890623f;
                }
                object->value98 = entity->value78 * 5.0f;
                if (entity->state94 == 0xD0) {
                    object->value98 = entity->value78 * 10.0f;
                }
                object->valueC4 = 0.99f;
                object->flagsD0 |= 0x100000;
                object->vector58 = offsets[i];
                entity->objectsFB8[i] = object;
            }
        }
        entity->valueA4 = 120.0f;
        fn_80129E1C(entity, 1, 1);
        entity->state91++;
        break;
    case 1:
        for (i = 0; i < entity->count9BA; i++) {
            GameEntity *part = entity->parts1060[i];

            if (part != NULL) {
                fn_800BE638(entity, part);
                if (entity->state94 == 0xCF) {
                    if (i <= 1) {
                        PSVECAdd(&part->transform.position, &offsets[0], &part->transform.position);
                    } else {
                        PSVECAdd(&part->transform.position, &offsets[i - 1], &part->transform.position);
                    }
                }
            }
        }
        entity->valueA4 -= dt;
        if ((entity->objectsFB8[i] != NULL && entity->objectsFB8[0]->type222 != 0x36E) || entity->valueA4 < 0.0f) {
            entity->flags7A8 |= 0x80000000;
            entity->state91++;
        }
        break;
    }
}
