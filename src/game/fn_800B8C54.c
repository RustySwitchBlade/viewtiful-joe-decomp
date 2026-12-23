#include "game.h"
#include "game_entity.h"

/* A damage record (fn_800DD9A0). */
typedef struct {
    s32 value0;
    GameVec3 position;
    u32 words10[3];
    f32 value1C;
    u32 words20[6];
} DamageRecord;

extern DamageRecord lbl_8021EB1C;

void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Raises value78, value7C and scale80 in steps of value52484. Until scale80 reaches 2.1 it also passes two damage
   records to fn_800DD9A0, valueA4 to either side along z, and raises valueA4; then it calls fn_800FE8C0. */
void fn_800B8C54(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    entity->value78 += step * 0.24f;
    entity->value7C += step * 0.6f;
    entity->scale80 += step * 0.24f;
    if (entity->value7C >= 1.7f) {
        entity->value7C = 1.0f;
    }
    if (entity->scale80 >= 2.1f) {
        fn_800FE8C0(entity, 2, 0);
    } else {
        DamageRecord record;

        record = lbl_8021EB1C;
        record.position.z = entity->valueA4;
        fn_800DD9A0(entity, &record);
        record = lbl_8021EB1C;
        record.position.z -= entity->valueA4;
        fn_800DD9A0(entity, &record);
        entity->valueA4 += step * 10.0f;
    }
}
