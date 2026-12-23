#include "game.h"

/* Per-effect work at Effect+0x114. */
typedef struct EffectWork {
    u8 pad0[0x14];
    s16 index14;
    u8 pad16[0x18 - 0x16];
    u32 flags18;
    GameEntity *entity1C;
} EffectWork;

/* Fields at Effect+0x300. */
typedef struct EffectPart {
    u8 pad0[0x4];
    GameVec3 offset04;
    u8 pad10[0x1C - 0x10];
    GameVec3 extent1C;
} EffectPart;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position; /* 0x40 */
    u8 pad4C[0x5C - 0x4C];
    f32 value5C;
    u8 pad60[0x68 - 0x60];
    f32 value68;
    u8 pad6C[0x90 - 0x6C];
    f32 value90;
    f32 value94;
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 stateA5;
    u8 padA6[0xB4 - 0xA6];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 kindCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0xEC - 0xD4];
    GameVec3 sizeEC;
    GameVec3 centerF8;
    u8 pad104[0x10C - 0x104];
    u32 mode10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work; /* 0x114 */
    u8 pad134[0x258 - 0x134];
    u32 link258;
    u8 pad25C[0x300 - 0x25C];
    EffectPart part; /* 0x300 */
    u8 pad328[0x364 - 0x328];
    f32 referenceY;
} Effect;

/* The spawned object fn_800F47C8 returns; only the fields written here are listed. */
typedef struct Spawned {
    u8 pad0[0x78];
    GameVec3 scale;
    u8 pad84[0x2C4 - 0x84];
    s32 value2C4;
    u8 pad2C8[0x804 - 0x2C8];
    u32 flags804;
} Spawned;

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
s32 fn_800D05D4(void *effect);
f32 fn_800DFDBC(s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_8018E070(void *position, s32 which);
Effect *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(void *, u32, s32, s32, s32, f32, f32, f32, f32);
void fn_800EA618(void *link, void *entity, s32 mode);
void fn_8019CAC0(void *);
void fn_800C5758(void *);

/* Runs the effect's state in stateA5: 0 creates entity1C, 1 raises value98 until a limit, 2 waits until
   position.y is below a limit and puts it there, and 3 creates the follow-up objects and releases the effect. */
void fn_800CFE14(Effect *e)
{
    EffectWork *work = &e->work;
    EffectPart *part = &e->part;
    GameEntity *entity = work->entity1C;
    GameVec3 position;
    GameVec3 scale;
    Effect *effect;

    switch (e->stateA5) {
    case 0:
        e->mode10C = 0x01040500;
        e->value98 = 0.01f;
        e->valueB4 = 208.0f;
        e->valueC4 = 1.0f;
        entity = fn_8009F3C4(-1, 3, 0x8E, 0, 0xFF, 0.0f, e->position.x, e->position.y, e->position.z, 0x202, 0xFF, 0);
        work->entity1C = entity;
        switch (e->kindCA) {
        case 0:
            entity->flagsA14 |= 0x40000000;
            break;
        case 1:
            work->flags18 |= 7;
            break;
        case 2:
            work->flags18 |= 0xB;
            break;
        case 3:
            work->flags18 |= 0x10;
            entity->flagsA14 |= 0x20000000;
            break;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_80129E1C(entity, 1, 0);
        }
        e->stateA5++;
        break;
    case 1:
        e->value98 += 0.01f;
        scale.x = e->value90 * e->value98;
        scale.y = e->value94 * e->value98;
        if (lbl_803381B0->flagsAA4 & 0x20000000) {
            fn_80129E1C(entity, 1, 0);
        }
        part->offset04.x = e->sizeEC.x * scale.x * 0.5f - e->centerF8.x * scale.x;
        part->offset04.y = -(e->sizeEC.y * scale.y) * 0.5f + e->centerF8.y * scale.y;
        part->offset04.z = 0.0f;
        part->extent1C.x = e->sizeEC.x * scale.x * 0.5f;
        part->extent1C.y = e->sizeEC.y * scale.y * 0.5f;
        part->extent1C.z = part->extent1C.x;
        entity->value7AC = e->sizeEC.x * scale.x * 0.5f - e->centerF8.x * scale.x;
        entity->angle7B0 = -(e->sizeEC.y * scale.y) * 2.0f / 3.0f + e->centerF8.y * scale.y;
        entity->value7B4 = 0.0f;
        entity->target7B8.z = entity->target7B8.y = entity->target7B8.x = e->sizeEC.x * scale.x * 0.5f;
        if (fn_800D05D4(e) == 0) {
            f32 limit = (lbl_803381B0->flagsAA4 & 0x40000000) ? 2.0f : 0.5f;

            if (e->value98 > limit) {
                e->flagsD0 |= 0x20000;
                e->value5C = -1.0f;
                e->value68 = -1.0f;
                e->stateA5++;
            }
        }
        break;
    case 2:
        if (e->value98 >= 1.0f) {
            entity->flagsA14 |= 0x08000000;
        }
        entity->transform.position = e->position;
        if (fn_800D05D4(e) == 0) {
            f32 limit = e->referenceY;
            f32 bottom;

            work->flags18 &= ~0x10000000;
            if (work->flags18 & 4) {
                f32 y = *(f32 *)((u8 *)lbl_803381B0 + 0x52424);

                if (limit < y) {
                    limit = y;
                    work->flags18 |= 0x10000000;
                }
            }
            if (work->flags18 & 8 && work->index14 != -1) {
                f32 y = fn_800DFDBC(work->index14);

                if (limit < y) {
                    limit = y;
                    work->flags18 |= 0x10000000;
                }
            }
            bottom = limit - (part->offset04.y - part->extent1C.y);
            if (e->position.y < bottom) {
                e->position.y = bottom;
                e->value5C = 0.0f;
                e->value68 = 0.0f;
                e->flagsD0 &= ~0x20000;
                e->stateA5++;
            }
        }
        break;
    case 3:
        position.x = e->position.x;
        position.y = e->position.y + (part->offset04.y - part->extent1C.y);
        position.z = e->position.z;
        if (e->value98 >= 1.0f && (work->flags18 & 0x10000002) == 0x10000002) {
            Spawned *spawned;

            fn_80129E1C(entity, 2, 0);
            spawned = fn_800F47C8(-1, 7, 0xD6, 0, 0xFF, 0.0f, position.x, position.y, position.z, 0x1000202, 0);
            if (spawned != NULL) {
                spawned->scale.x = e->value98 * 0.8f;
                spawned->scale.y = e->value98 * 0.8f;
                spawned->scale.z = e->value98 * 0.8f;
                spawned->value2C4 = 1;
                if (work->flags18 & 4) {
                    spawned->flags804 |= 0x40000000;
                }
                fn_8018E070(&position, 0);
            }
            effect = fn_800C513C(0x2A1, 5, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0x8000, (u8)e->valueB4, 0x10, 0, e->valueC4, e->value98, 0.0f, 0.0f);
                effect->kindCA = 1;
                if (spawned != NULL) {
                    fn_800EA618(&effect->link258, spawned, 0);
                }
                effect->flagsD0 |= 0x2000000;
            }
        } else if (work->flags18 & 0x10) {
            if (e->value98 >= 1.0f && !(work->flags18 & 0x20000000)) {
                GameEntity *object;

                fn_80129E1C(entity, 3, 0);
                object = fn_8009F3C4(-1, 3, 0xC4, 0, 0xFF, 0.0f, position.x, position.y, position.z, 0x202,
                                     0xFF, 0);
                if (object != NULL) {
                    object->timerB0 = e->value98 * 0.5f;
                }
            } else {
                fn_80129E1C(entity, 3, 0);
                effect = fn_800C513C(0x245, 0, &position);
                if (effect != NULL) {
                    fn_800C52FC(effect, 0x8000, (u8)e->valueB4, 0x10, 0, e->valueC4, e->value98 * 2.0f, 0.0f,
                                0.0f);
                }
            }
        } else if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_80129E1C(entity, 2, 0);
            effect = fn_800C513C(0x2A1, 5, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0x8000, (u8)e->valueB4, 0x10, 0, e->valueC4, e->value98, 0.0f, 0.0f);
                effect->kindCA = 1;
            }
        } else {
            fn_80129E1C(entity, 0, 0);
            effect = fn_800C513C(0x28B, 0, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0x8000, (u8)e->valueB4, 0x10, 0, e->valueC4, e->value98 + 2.0f, 0.0f, 0.0f);
            }
        }
        if (entity != NULL) {
            entity->flags7A8 |= 0x80000000;
        }
        fn_8019CAC0(e);
        return;
    }
    fn_800C5758(e);
}
