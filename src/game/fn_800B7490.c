#include "game.h"
#include "game_entity.h"

#define ID_304(entity) (*(s32*)((u8*)(entity) + 0x304))

extern u8 lbl_8021E704[];
extern u8 lbl_8021E73C[];
extern u8 lbl_8021E774[];
extern u8 lbl_8021E7AC[];
void* fn_800DD9A0(GameEntity* entity, const void* table);
int fn_80129E1C(GameEntity* entity, int sound, int b);

/* Registers hit tables and repeats a sound while flagsA14 is not negative, turns the entity by offset268.z, and moves the
 * listed entities whose id30C or id314 equals the id at 0x304 along y and z. */
void fn_800B7490(GameEntity* entity)
{
    GameEntity* list[256];
    f32 step = lbl_803381B0->value52484;
    s32 id;
    int count;
    s16 i;

    entity->valueA4 += 1.0f;
    if ((s32)entity->flagsA14 >= 0) {
        fn_800DD9A0(entity, lbl_8021E73C);
        entity->owner1060 = fn_800DD9A0(entity, lbl_8021E704);
        if (entity->flagsA14 & 0x40000000) {
            fn_800DD9A0(entity, lbl_8021E7AC);
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                if (entity->valueA4 > 240.0f) {
                    fn_80129E1C(entity, 1, 0);
                    entity->valueA4 = 0.0f;
                }
            } else {
                if (entity->valueA4 > 156.0f) {
                    fn_80129E1C(entity, 0, 0);
                    entity->valueA4 = 0.0f;
                }
            }
        } else {
            fn_800DD9A0(entity, lbl_8021E774);
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                if (entity->valueA4 > 82.8f) {
                    fn_80129E1C(entity, 3, 0);
                    entity->valueA4 = 0.0f;
                }
            } else {
                if (entity->valueA4 > 41.4f) {
                    fn_80129E1C(entity, 2, 0);
                    entity->valueA4 = 0.0f;
                }
            }
        }
    } else {
        entity->offset268.z = 0.0f;
    }

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        entity->transform.rotation.x -= entity->offset268.z * 0.5f * step * 3.1415927f / 180.0f;
    } else {
        entity->transform.rotation.x -= entity->offset268.z * 3.1415927f / 180.0f;
    }

    id = ID_304(entity);
    count = fn_800EA708(list, 0x2003, 128);
    for (i = 0; i < count; i++) {
        GameEntity* other = list[i];

        if (other->id30C == id && other->transform.position.y <= other->referenceY) {
            other->transform.position.z -= entity->offset268.z * step;
            other->transform.position.y -= entity->offset268.z * step;
        }
        if (other->id314 == id && other->transform.position.y >= other->limit2E0) {
            other->transform.position.z += entity->offset268.z * step;
            other->transform.position.y += entity->offset268.z * step;
        }
    }
}
