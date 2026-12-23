#include "game.h"

/* The 0x38-byte record passed to fn_800DD9A0. */
typedef struct DamageRecord {
    u32 words[13];
    u32 value34;
} DamageRecord;

extern GameVec3 lbl_802C62E0;
extern DamageRecord lbl_8021DF60[];
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void fn_800AA2FC(GameEntity *, s32, s32);
s32 fn_800A9F7C(GameEntity *);
s32 fn_800A9BA0(GameEntity *);
void fn_800AA1F0(GameEntity *, s32, s32, s32, u32, s32);
s32 fn_800A2080(GameEntity *, GameVec3 *);
s32 fn_80129D10(s32, s32);
s32 fn_800DD9A0(GameEntity *, DamageRecord *);

void fn_800A9904(GameEntity *entity)
{
    entity->valueA4 += lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        if (entity->objectFE0->type222 == 0x2C8) {
            fn_800AA1F0(entity, 3, fn_800A9F7C(entity), 0, entity->value84, 0);
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 1:
        fn_800AA2FC(entity, 1, 0);
        if (entity->valueA4 > 20.0f) {
            entity->state92++;
        }
        PSVECAdd(&lbl_802C62E0, (GameVec3 *)&entity->value7AC, &entity->transform.position);
        break;
    case 2: {
        DamageRecord damage;

        entity->objectFE0->value10B = 0x10;
        fn_800A2080(entity, 0);
        fn_80129D10(0, 0x70);
        damage = lbl_8021DF60[6];
        if (fn_800A9BA0(entity) == 0) {
            damage.value34 = 0x44;
        }
        fn_800DD9A0(entity, &damage);
        entity->flags9B6 &= ~2;
        PSVECAdd(&lbl_802C62E0, (GameVec3 *)&entity->value7AC, &entity->transform.position);
        entity->valueA4 = 0.0f;
        entity->state92++;
    }
    case 3:
        if (entity->valueA4 > 10.0f) {
            if (fn_800A9BA0(entity) == 0) {
                lbl_803381B0->value1BC8 = 0.0f;
                lbl_803381B0->value1BBC = 0.0f;
                lbl_803381B0->flagsA78 &= ~0x00800000;
            }
            entity->objectFE0->flags10C = 0x01040100;
            entity->objectFE0->valueB4 = 200.0f;
            entity->state92++;
        }
        break;
    case 4:
        if (entity->objectFE0->valueB4 > 10.0f) {
            entity->objectFE0->valueB4 -= 10.0f;
        } else {
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
