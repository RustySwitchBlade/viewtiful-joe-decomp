#include "game.h"

typedef struct SpawnDef {
    u8 pad0[8];
    s32 type;
    s32 subtype;
    u8 pad10[0x18 - 0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad24[0x2C - 0x24];
} SpawnDef;

typedef struct SpawnList {
    u32 count;
    SpawnDef *defs;
} SpawnList;

typedef struct SpawnGroup {
    u8 trigger;
    s8 counter;
    u8 maxLive;
    s8 maxSpawned;
    u16 interval;
    u16 value6;
    u16 flags;
    u8 handler;
    u8 condition; /* a flag number, or a mask of groups; see fn_8018D1FC */
} SpawnGroup;

typedef struct Stage {
    u8 pad0[0xA2];
    s16 spawnedA2;
    f32 timerA4;
    u8 padA8[0xD4 - 0xA8];
    u8 padD4[0x19C - 0xD4];
    s8 state19C;
    u8 pad19D[3];
    s16 spawned[1];
} Stage;

/* Fields of the global work block that game.h types differently: the flag words as arrays, and two state bytes. */
typedef struct Work {
    u8 pad0[0xF1];
    s8 stateF1;
    u8 padF2[0x144 - 0xF2];
    u32 flags144[8];
    u8 pad164[0xA90 - 0x164];
    u32 flagsA90[2];
    u8 padA98[0xAB0 - 0xA98];
    u32 flagsAB0[(0xAF4 - 0xAB0) / 4];
    s8 stateAF4;
} Work;

#define WORK ((Work *)lbl_803381B0)
#define SPAWNED_BITS(stage) ((u32 *)((u8 *)(stage) + 0xD4))

GameEntity *fn_8009F350(SpawnDef *def);
void *fn_800A016C(GameEntity *entity);
void fn_800F4758(SpawnDef *def);
void fn_8018B828(GameEntity *entity, SpawnGroup *group);

void fn_8018CA28(Stage *stage, s32 bit, SpawnGroup *group, SpawnList *list, s32 mode)
{
    s16 count = list->count;
    SpawnDef *def = list->defs;
    GameEntity *entity;
    s16 i;

    if (lbl_803381B0->flagsA70 & 0x04000000) {
        return;
    }
    for (i = 0; i < count; i++, def++) {
        if (mode == 0) {
            entity = fn_8009F350(def);
            if (entity != NULL) {
                if (def->x != 0.0f) {
                    entity->flags7A8 &= ~1;
                    entity->transform.position.x = def->x;
                }
                entity->referenceY = def->y;
                *((u8 *)entity + 0x105E) = group->value6;
                fn_8018B828(entity, group);
            }
        }
        if (mode == 1) {
            fn_800F4758(def);
        }
    }
    SPAWNED_BITS(stage)[bit >> 5] |= 0x80000000 >> (bit & 31);
}

/*
 * Spawns every entry of the list at once if the group's trigger flag is set; with flag 0x100, only if the live
 * entities of the first entry's type plus the new ones stay within maxLive. With flag 0x200 the entity that brings
 * the stage's count to maxSpawned gets flag 0x2000 and is passed to fn_800A016C. Then sets the given bit in the
 * stage's mask.
 */
void fn_8018CB38(Stage *stage, s32 bit, SpawnGroup *group, SpawnList *list, s32 mode)
{
    s16 count = list->count;
    SpawnDef *def = list->defs;
    s16 live = 0;
    GameEntity *entity;
    s16 i;

    if (group->flags & 0x100) {
        s32 maxLive = group->maxLive;

        entity = lbl_803381B0->entityListC78;
        while (entity != NULL) {
            if (entity->state94 == def->type && (entity->flags790 & 0x100)) {
                live++;
            }
            entity = entity->next784;
        }
        if (live + count > maxLive) {
            return;
        }
    }
    if (!(WORK->flagsAB0[group->trigger >> 5] & (0x80000000 >> (group->trigger & 31)))) {
        return;
    }
    for (i = 0; i < count; i++, def++) {
        switch (mode) {
        case 0:
            entity = fn_8009F350(def);
            if (entity != NULL) {
                if (def->x != 0.0f) {
                    entity->flags7A8 &= ~1;
                    entity->transform.position.x = def->x;
                }
                if (group->flags & 0x200) {
                    stage->spawnedA2++;
                    if (stage->spawnedA2 == group->maxSpawned) {
                        entity->flags790 |= 0x2000;
                        fn_800A016C(entity);
                    }
                }
                entity->referenceY = def->y;
                *((u8 *)entity + 0x105E) = group->value6;
                fn_8018B828(entity, group);
            }
            break;
        case 1:
            fn_800F4758(def);
            break;
        }
    }
    SPAWNED_BITS(stage)[bit >> 5] |= 0x80000000 >> (bit & 31);
}

s16 fn_800D7698(s32 id);
u32 fn_8019D630(void);

/*
 * Spawns one entry of the list each time the stage's timerA4, reloaded with the group's interval,
 * runs out, while the group is active and below its live limit and its total limit (with flag 0x20,
 * the live count is held below fn_800D7698(1) instead of checking the total). Sets the given bit in
 * the stage's mask at 0xD4 once the total limit is reached or, with flag 0x20, when stateAF4 is -1
 * and the value kept from the last call (state19C) was above 0.
 */
void fn_8018CD04(Stage *stage, s32 bit, SpawnGroup *group, SpawnList *list)
{
    GameEntity *player = &lbl_802C6280;
    SpawnDef *defs = list->defs;
    s32 maxSpawned = group->maxSpawned;
    f32 dt = lbl_803381B0->value52484;
    s16 i = 0;
    s16 live = 0;
    GameEntity *e = lbl_803381B0->entityListC78;
    GameEntity *entity = NULL;
    s32 active = 0;
    s32 state = 0;
    s16 start = 0;
    s32 spawned;
    s32 spawn;

    if (list->count == 0) {
        return;
    }
    if (maxSpawned == -1) {
        maxSpawned = 0x7F;
    }
    spawned = stage->spawned[group->counter];
    if (WORK->flagsAB0[group->trigger >> 5] & (0x80000000 >> (group->trigger & 31))) {
        state = 1;
    }
    if ((group->flags & 2) || (group->flags & 4)) {
        for (i = 0; i < list->count; i++) {
            if (defs[i].z - player->position184.z < 400.0f && defs[i].z - player->position184.z > -400.0f
                && defs[i].y - player->position184.y < 600.0f && defs[i].y - player->position184.y > -600.0f) {
                state |= 2;
                break;
            }
        }
    }
    if (group->flags & 0x80) {
        if (group->flags & 8) {
            start = stage->spawned[group->counter];
        }
        for (i = start; i < list->count; i++) {
            if (defs[i].z - player->position184.z < 400.0f && defs[i].z - player->position184.z > 0.0f
                && defs[i].y - player->position184.y < 600.0f && defs[i].y - player->position184.y > -600.0f) {
                state |= 4;
                break;
            }
        }
    }
    if (group->flags & 2) {
        if (state & 1) {
            if (state & 2) {
                active = 1;
            }
        }
    } else if (group->flags & 4) {
        if (state & 2) {
            active = 1;
        }
    } else if (group->flags & 0x80) {
        if (state & 4) {
            active = 1;
        }
    } else if (state & 1) {
        active = 1;
    }
    if (!active) {
        return;
    }
    stage->timerA4 -= dt;
    if (stage->timerA4 < 0.0f) {
        spawn = 0;
        stage->timerA4 = group->interval;
        if (group->flags & 0x1000) {
            while (e != NULL) {
                if (e->flags790 & 0x100) {
                    live++;
                }
                e = e->next784;
            }
        } else {
            while (e != NULL) {
                if (e->state94 == defs->type && (e->flags790 & 0x100)
                    && (!(group->flags & 0x400) || e->state95 == defs->subtype)) {
                    live++;
                }
                e = e->next784;
            }
        }
        if (group->flags & 0x20) {
            if (live < group->maxLive && live < fn_800D7698(1)) {
                spawn = 1;
            }
        } else if (live < group->maxLive && spawned < maxSpawned) {
            spawn = 1;
        }
        if (spawn) {
            if (group->flags & 8) {
                if (!(group->flags & 0x80)) {
                    i = stage->spawned[group->counter];
                }
            } else if (!(group->flags & 2) && !(group->flags & 4) && !(group->flags & 0x80)) {
                i = fn_8019D630() % list->count;
            }
            if (group->flags & 0x10) {
                if (spawned - maxSpawned == 1 || fn_800D7698(1) - live == 1) {
                    i = list->count - 1;
                }
            }
            entity = fn_8009F350(&defs[i]);
            if (entity != NULL) {
                stage->timerA4 = group->interval;
                fn_8018B828(entity, group);
                stage->spawned[group->counter]++;
            }
        }
    }
    if (stage->spawned[group->counter] >= maxSpawned) {
        SPAWNED_BITS(stage)[bit >> 5] |= 0x80000000 >> (bit & 31);
    }
    if (group->flags & 0x20) {
        if (stage->state19C > 0 && WORK->stateAF4 == -1) {
            SPAWNED_BITS(stage)[bit >> 5] |= 0x80000000 >> (bit & 31);
        }
        stage->state19C = WORK->stateAF4;
    }
}

/*
 * Runs the handler of each group whose bit in the stage's mask is still clear and whose condition holds: a flag in
 * flagsA90 (group flag 0x800), a set of bits of the stage's mask (0x40), or else a flag in flags144, 0 meaning none.
 * The bits found for 0x40 are kept from one group to the next and must equal the condition exactly, so those found for
 * an earlier group can stop a later one.
 * Group flags 0x2000, 0x4000 and 0x8000 limit a group to stateF1 0, 1, and 2 or 3.
 */
void fn_8018D1FC(Stage *stage, s32 count, SpawnGroup *groups, SpawnList *lists, s32 mode)
{
    void (*handlers[3])(Stage *, s32, SpawnGroup *, SpawnList *, s32) = { fn_8018CA28, fn_8018CB38, fn_8018CD04 };
    u8 mask = 0;
    s16 i;
    s16 j;

    if (lbl_803381B0->flagsA70 & 0x01000000) {
        return;
    }
    for (i = 0; i < count; i++) {
        SpawnGroup *group = &groups[i];
        SpawnList *list = &lists[i];

        if (group->handler != 0 && (lbl_803381B0->flagsA70 & 0x08000000)) {
            continue;
        }
        if (SPAWNED_BITS(stage)[i >> 5] & (0x80000000 >> (i & 31))) {
            continue;
        }
        if (group->flags & 0x800) {
            if (!(WORK->flagsA90[group->condition >> 5] & (0x80000000 >> (group->condition & 31)))) {
                continue;
            }
        } else if (group->flags & 0x40) {
            for (j = 0; j < 8; j++) {
                if ((group->condition >> j) & 1) {
                    if (SPAWNED_BITS(stage)[j >> 5] & (0x80000000 >> (j & 31))) {
                        mask |= 1 << j;
                    }
                }
            }
            if (group->condition != mask) {
                continue;
            }
        } else if (group->condition != 0) {
            if (!(WORK->flags144[group->condition >> 5] & (0x80000000 >> (group->condition & 31)))) {
                continue;
            }
        }
        if (group->flags & 0xE000) {
            if (WORK->stateF1 == 1) {
                if (!(group->flags & 0x4000)) {
                    continue;
                }
            } else if (WORK->stateF1 == 2 || WORK->stateF1 == 3) {
                if (!(group->flags & 0x8000)) {
                    continue;
                }
            } else if (WORK->stateF1 == 0) {
                if (!(group->flags & 0x2000)) {
                    continue;
                }
            }
        }
        handlers[group->handler](stage, i, group, list, mode);
    }
}
