#include "game.h"
#include "game_entity.h"

/* flagsA14 and flags17C as arrays of bits, numbered from the top bit of the first word. */
typedef struct EntityBits {
    u32 words[2];
} EntityBits;

/* An entity that owns two groups of parts: mode9BA pointers, then count9B6 more. */
typedef struct PartOwner {
    u8 pad0[0x9B6];
    s16 count9B6;
    u8 pad9B8[0x1060 - 0x9B8];
    GameEntity *parts[1];
} PartOwner;

/* Two bytes of Game. The padding is in words so that the struct is 4-aligned, as Game is: the original tests both
   bytes in one word load. */
typedef struct GameModes {
    u32 pad0[0xC8C / 4];
    u8 modeC8C;
    u8 modeC8D;
} GameModes;

/* The table fn_800DD9A0 takes. */
typedef struct HitSpec {
    s32 id;
    GameVec3 offset;
    GameVec3 rotation;
    GameVec3 size;
    s32 value28;
    u16 value2C;
    u16 value2E;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} HitSpec;

typedef struct HitSource {
    u8 pad0[0x28];
    GameEntity *entity28;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

/* The fields of fn_800C513C's object that are set here. */
typedef struct SpawnedObject {
    u8 pad0[0x5C];
    f32 value5C;
    u8 pad60[0x98 - 0x60];
    f32 value98;
    f32 value9C;
    u8 padA0[0xC4 - 0xA0];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
} SpawnedObject;

#define OWNER ((PartOwner *)entity)
#define MODES ((GameModes *)lbl_803381B0)

s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);
void fn_800BE208(GameEntity *);
void fn_800BE2D0(GameEntity *, GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
void fn_800A270C(GameEntity *, s32);
SpawnedObject *fn_800C513C(s32, s32, GameVec3 *);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);
void fn_800BE638(GameEntity *, GameEntity *);
void fn_800BE84C(GameEntity *, GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800DD4C4(GameEntity *);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Updates the first group of parts and calls fn_800FE8C0 once all their bits in flagsA14 are set. In state 0 the entity
 * moves up until it is above timer9D8, slows down, and then sets the state and vectors of the second group. */
void fn_800BDF2C(GameEntity *entity)
{
    s16 count = 0;
    s16 i;
    GameEntity *part;

    for (i = 0; i < entity->mode9BA; i++) {
        part = OWNER->parts[i];
        if (part != NULL) {
            fn_800BE2D0(entity, part);
        }
        if (((EntityBits *)&entity->flagsA14)->words[i >> 5] & (0x80000000 >> (i & 31))) {
            count++;
        }
    }
    fn_800BE208(entity);
    if (count >= entity->mode9BA) {
        fn_800FE8C0(entity, 3, 0);
    }
    switch (entity->state91) {
    case 0:
        switch (entity->state93) {
        case 0:
            if (MODES->modeC8C == 6 && MODES->modeC8D == 3) {
                entity->countA2 = fn_80005378(2, -1, 10.0f);
            }
            entity->valueA4 = 10.0f;
            entity->state93++;
            /* fall through */
        case 1:
            entity->transform.position.y += entity->valueA4;
            if (entity->transform.position.y > entity->timer9D8) {
                entity->state93++;
            }
            break;
        case 2:
            entity->valueA4 -= 0.1f;
            entity->transform.position.y += entity->valueA4;
            if (entity->valueA4 < 0.0f) {
                if (MODES->modeC8C == 6 && MODES->modeC8D == 3) {
                    fn_80005490(entity->countA2);
                }
                entity->countA2 = -1;
                for (i = 0; i < OWNER->count9B6; i++) {
                    part = OWNER->parts[entity->mode9BA + i];
                    if (part != NULL) {
                        part->state91 = part->state95;
                        *(GameVec3 *)&part->value7AC = *(GameVec3 *)&entity->value7AC;
                        part->target7B8 = *(GameVec3 *)&entity->value7AC;
                        *(GameVec3 *)&part->value7C4 = *(GameVec3 *)&entity->value7C4;
                        if (MODES->modeC8C == 6 && MODES->modeC8D == 3 && part->state91 == 3) {
                            part->value7C4 = 1.0f;
                            part->value7C8 = 8.0f;
                        }
                    }
                }
                entity->state91++;
            }
            break;
        }
        break;
    case 1:
        /* The original has only an empty loop over the second group here. The counting body is a guess; nothing reads its
           result. */
        count = 0;
        for (i = 0; i < OWNER->count9B6; i++) {
            if (OWNER->parts[entity->mode9BA + i] != NULL) {
                count++;
            }
        }
        break;
    }
}

/* Every 64 time units: sets bit count9BC + 1 of flags17C, clears the other two of bits 1 to 3, and moves count9BC on
 * to the next of 0, 1 and 2. */
void fn_800BE208(GameEntity *entity)
{
    s16 i;

    entity->value9E4 -= lbl_803381B0->value52484;
    if (entity->value9E4 < 0.0f) {
        for (i = 0; i < 3; i++) {
            if (entity->count9BC == i) {
                ((EntityBits *)&entity->flags17C)->words[(i + 1) >> 5] |= 0x80000000 >> ((i + 1) & 31);
            } else {
                ((EntityBits *)&entity->flags17C)->words[(i + 1) >> 5] &= ~(0x80000000 >> ((i + 1) & 31));
            }
        }
        entity->value9E4 = 64.0f;
        entity->count9BC++;
        if (entity->count9BC > 2) {
            entity->count9BC = 0;
        }
    }
}

/* Updates one part of the owner: reacts when the count in its hit block is set, then, if its mode15B is 0, places it
 * at its offset from the owner and marks it in the owner's bit fields when its valueFAC is 0 or less. The two arms
 * that call fn_80005378 are the same, as in the original. */
void fn_800BE2D0(GameEntity *owner, GameEntity *part)
{
    HitSpec spec = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 145.0f, 145.0f, 145.0f }, 0, 1, 0, 10 };
    f32 dt = lbl_803381B0->value52484;
    HitInfo *hit = (HitInfo *)((u8 *)part + 0x5E8);
    s32 count = 1;
    GameVec3 position;
    GameVec3 offset = { 0.0f, 0.0f, 0.0f };

    if (hit->count102 != 0) {
        SpawnedObject *object;
        s8 i;

        owner->flagsA14 |= 0x40000000;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            count = 2;
            if (hit->sourceC0->entity28->state94 == 0xDB) {
                fn_800FE970(&lbl_802C6280, part, 0, &offset, 450.0f, 0x4000, 10);
                count = 4;
            }
        }
        fn_800A270C(part, 100);
        position = part->vector19C;
        position.x -= 100.0f;
        for (i = 0; i < 1; i++) {
            object = fn_800C513C(0x141, 0x33, &position);
            if (object != NULL) {
                object->flagsD0 |= 0x10A000;
                object->value98 = count * 4.0f;
                object->valueCA = 2;
                object->flags10C = 0x1040100;
            }
        }
        if (part->valueFAC < 0) {
            fn_80005378(2, 5, 10.0f);
        } else {
            fn_80005378(2, 5, 10.0f);
        }
        part->valueA4 = 3.0f;
    }
    owner->state830 = 0;
    if (lbl_803381B0->value52430 == 0) {
        part->mode15B = 0;
    }
    if (part->mode15B == 0) {
        part->valueA4 -= dt;
        if (part->valueA4 < 0.0f) {
            part->valueA4 = 0.0f;
            part->flags8C &= ~0x10100000;
        } else {
            part->flags8C |= 0x10100000;
        }
        fn_800FE8C0(part, 1, 0);
        PSVECAdd(&owner->transform.position, (GameVec3 *)&part->value7AC, &part->transform.position);
        if (part->valueFAC <= 0) {
            EntityBits *bits;

            owner->index9B8 |= 1 << part->flags9B6;
            fn_800BE84C(owner, part);
            bits = (EntityBits *)&owner->flagsA14;
            bits->words[part->flags9B6 >> 5] |= 0x80000000 >> (part->flags9B6 & 31);
            part->flags8C |= 0x10100000;
            part->flags8C &= ~4;
        } else {
            fn_800BE638(owner, part);
            fn_800DD9A0(part, &spec);
        }
    }
    fn_800DD4C4(part);
}

/* Creates objects at the part's vector19C, 100 lower in x, on two timers, while its valueFAC is below 100 (type
 * 0x823C) and below 50 (type 0x141, at a random offset in y and z). */
void fn_800BE638(GameEntity *owner, GameEntity *part)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 position;
    SpawnedObject *object;

    part->valueA8 -= dt;
    if (part->valueA8 < 0.0f) {
        if (part->valueFAC < 100) {
            position = part->vector19C;
            position.x -= 100.0f;
            part->timerB0 -= dt;
            if (part->timerB0 < 0.0f) {
                object = fn_800C513C(0x823C, 1, &position);
                if (object != NULL) {
                    object->flagsD0 |= 0x102000;
                    object->value98 = fn_8019D6A4() * 5.0f + 1.0;
                    object->value5C = fn_8019D6A4() * 10.0f + 5.0f;
                    object->value9C = 0.05f;
                    object->valueC4 = 0.94f;
                }
                part->timerB0 = 6.0f;
            }
        }
        if (part->valueFAC < 50) {
            position.y += fn_8019D704() * 200.0f;
            position.z += fn_8019D704() * 400.0f;
            object = fn_800C513C(0x141, 0x33, &position);
            if (object != NULL) {
                object->flagsD0 |= 0x10A000;
                object->value98 = fn_8019D6A4() * 3.0f + 0.1;
                if (owner->kind90 == 3) {
                    object->value98 *= fn_8019D6A4() * 3.0f + 1.0f;
                }
                object->valueCA = 2;
                object->flags10C = 0x1040100;
            }
        }
        part->valueA8 = fn_8019D6A4() * 14.0f + 10.0f;
    }
}
