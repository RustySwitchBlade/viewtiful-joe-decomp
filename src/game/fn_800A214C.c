#include "game.h"
#include "game_entity.h"

s32 fn_80129D10(s32, s32);
void fn_800A26D0(GameEntity *entity);
void fn_800A3B84(GameEntity *entity);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);

/* Counts valueFB0 down by a step and subtracts damage from valueFAC, never below 1, whenever the count is a multiple of
   20 steps. Returns the count, or -1 when it was already 0. */
s32 fn_800A214C(GameEntity *entity, s16 damage)
{
    f32 step = lbl_803381B0->value52484 * 10.0f;
    s32 result;

    if ((s16)entity->valueFB0 != 0) {
        entity->valueFB0 -= (u32)step;
        step *= 20.0f;
        if ((s16)entity->valueFB0 % (u32)step == 0) {
            entity->valueFAC -= damage;
        }
        if (entity->valueFAC <= 0) {
            entity->valueFAC = 1;
        }
        if ((s16)entity->valueFB0 <= 0) {
            entity->valueFB0 = 0;
        }
        result = (s16)entity->valueFB0;
    } else {
        result = -1;
    }
    return result;
}

/* Counts value1050 down; when it runs out while state1041 is 1, calls fn_800A26D0. */
void fn_800A2260(GameEntity *entity)
{
    entity->value1050 -= (s32)(lbl_803381B0->value52484 * 10.0f);
    if ((s16)entity->value1050 <= 0) {
        entity->value1050 = 0;
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
    }
}

/* Sets state1041 to 1 and value1050 to value, unless one of two game flags is set, value1054 is below maximum or
   state1041 is 2. If state1041 was not 1 yet, it also runs the callback and creates a type-0x103 object. */
void fn_800A22D0(GameEntity *entity, void (*callback)(GameEntity *, s32), s16 value, u32 maximum, s32 mode, f32 scale)
{
    GameWorldObject *object;

    if (lbl_803381B0->flags574 & 0x00800000) {
        return;
    }
    if (lbl_803381B0->flagsA70 & 0x08000000) {
        return;
    }
    if (maximum > entity->value1054) {
        return;
    }
    if (entity->state1041 == 2) {
        return;
    }
    if (entity->state1041 != 1) {
        if (mode == 0) {
            callback(entity, 0x122);
        } else {
            callback(entity, 0x11F);
        }
        fn_80129D10(0, 0x3F);
        object = fn_800C503C(0x103, 0, entity->value84, 0);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = scale * entity->scale80;
            object->valueD4 = -1;
            if (mode != 0) {
                *(f32 *)((u8 *)object + 0xA8) = 0.0f;
                *(f32 *)((u8 *)object + 0xAC) = 0.0f;
            }
        }
    }
    entity->value1050 = value;
    entity->value1054 = 0;
    entity->state1041 = 1;
    entity->state830 = 0xFF;
}

void fn_800A23F8(GameEntity *entity, void (*callback)(GameEntity *, s32), s16 value, u32 maximum, f32 scale)
{
    fn_800A22D0(entity, callback, value, maximum, 0, scale);
}

/* Unlinks the links8B4 objects (fn_800A3B84) and sets state1041 to 2, unless flag 0x00800000 is set. The callers also
   pass a callback and a value, which are not used. */
void fn_800A241C(GameEntity *entity, void (*callback)(GameEntity *, s32), s32 value)
{
    if (!(lbl_803381B0->flags574 & 0x00800000)) {
        fn_800A3B84(entity);
        entity->value1050 = 0;
        entity->state1041 = 2;
    }
}

/*
 * Empties the 32 links8B4 slots; for a slot that was already empty it creates a type-0x122 object. Each of these
 * objects gets in vector58 an offset of length 20 in one of eight directions, 45 degrees apart and counted from
 * rotation.y, and in value68 and value6C minus a twentieth of the offset's y and z. Then creates a type-0x117 object
 * and clears value1050, state830 and state1041.
 */
void fn_800A2464(GameEntity *entity)
{
    GameWorldObject *object;
    u32 i;

    for (i = 0; i < 32; i++) {
        GameVec3 v;
        GameMatrix m;

        if (entity->links8B4[i] != NULL) {
            object = (GameWorldObject *)entity->links8B4[i];
            object->valueD4 = 30;
            object->valueA4 = 2;
            object->valueB4 = 255.0f;
            entity->links8B4[i] = NULL;
        } else {
            object = fn_800C503C(0x122, 4, entity->value84, 0);
            if (object == NULL) {
                continue;
            }
            object->value120 = 1;
        }
        v.x = entity->transform.rotation.y - (i & 7) * 0.7853982f;
        v.y = 0.0f;
        v.z = 0.0f;
        while (v.x >= 3.1415927f) {
            v.x -= 6.2831855f;
        }
        while (v.x <= -3.1415927f) {
            v.x += 6.2831855f;
        }
        fn_800F89C4(m, v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 20.0f;
        PSMTXMultVec(m, &v, &object->vector58);
        object->value68 = -(object->vector58.y / 20.0f);
        object->value6C = -(object->vector58.z / 20.0f);
        object->position90.z *= 0.8f;
        object->value9C = 0.02f;
    }
    object = fn_800C503C(0x117, 1, entity->value84, 0);
    if (object != NULL) {
        object->flags10C = 0x01040100;
        object->position90.z = 3.0f;
    }
    entity->value1050 = 0;
    entity->state830 = 0;
    entity->state1041 = 0;
}

/* Unlinks the links8B4 objects (fn_800A3B84) and clears value1050, state830 and state1041. */
void fn_800A26D0(GameEntity *entity)
{
    fn_800A3B84(entity);
    entity->value1050 = 0;
    entity->state830 = 0;
    entity->state1041 = 0;
}

/* Placeholder: fn_800A28EC's table, which reads it by name. This file's pool holds a double, so its section also ends
   8-aligned, after the table. */
const s8 lbl_801FED3C[18] __attribute__((section(".rodata"))) = {
    10, -25, 36, -45, 18, -9, 10, -25, 36, -45, 18, -9, 10, -25, 36, -45, 18, -9,
};
