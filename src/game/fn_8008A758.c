#include "game.h"
#include "game_entity.h"

#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))

extern f32 lbl_8033813C;
GameEntity *fn_800E99CC(s32 id, GameEntity *entity, int selector);
f32 fn_800E94BC(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Bits are numbered from the top of the word. */
static inline void ClearBit(u32 *bits, int n) {
    u32 *word = bits + (n >> 5);
    *word &= ~(0x80000000U >> (n & 31));
}

static inline void SetBit(u32 *bits, int n) {
    u32 *word = bits + (n >> 5);
    *word |= 0x80000000U >> (n & 31);
}

/*
 * While the player's flag 0x100000 in flags174 is set and its id30C equals this entity's word at 0x304, valueA8 is held
 * at 30; if it had run out, timerAC first gets a new value from 0.1 to 1. Otherwise valueA8 counts down and clears
 * timerAC when it runs out. timerB0 approaches timerAC, sets the entity's y and plays a sound at each new tenth. Bits
 * 1-10 of the child's flags17C are cleared up to timerB0's tenth and set above it. When timerB0 has reached timerAC
 * at 5 or at 10 tenths, kind90 becomes 1 and state91 1 or 2, once each (top two bits of flagsA14).
 */
void fn_8008A758(GameEntity *entity) {
    u16 sounds[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    GameEntity *player = &lbl_802C6280;
    GameEntity *child = entity->owner1060;
    f32 old;
    s16 step;
    s16 target;
    s16 i;

    if ((player->flags174 & 0x100000) && fn_800E99CC(S32AT(entity, 0x304), player, 0) != NULL) {
        if (entity->valueA8 <= 1.1920929e-07f) {
            if (player->kind90 == 1 && player->state91 == 0xE) {
                entity->timerAC = (F32AT(player, 0x10F8) - entity->angle7B0) / 1600.0f;
                if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
                    entity->timerAC *= 0.5f;
                }
            }
            if (entity->timerAC < 0.1f) {
                entity->timerAC = 0.1f;
            }
            if (entity->timerAC < 0.0f) {
                entity->timerAC = 0.0f;
            }
            if (entity->timerAC > 1.0f) {
                entity->timerAC = 1.0f;
            }
            fn_80129E1C(entity, 12, 0);
        }
        entity->valueA8 = 30.0f;
    } else {
        entity->valueA8 -= lbl_8033813C;
        if (entity->valueA8 <= 1.1920929e-07f) {
            entity->valueA8 = 0.0f;
            entity->timerAC = 0.0f;
        }
    }

    old = entity->timerB0;
    entity->timerB0 += fn_800E94BC(old, entity->timerAC, 0.01f);
    entity->transform.position.y = entity->timerB0 * -90.0f + 60.0f;
    if ((s32)(old * 10.0f) != (s32)(entity->timerB0 * 10.0f)) {
        s16 index = (s32)(entity->timerB0 * 10.0f) - 1;
        if (index >= 0 && index < 10) {
            fn_80129E1C(entity, sounds[index], 0);
        }
    }

    step = (s32)(entity->timerB0 * 10.0f);
    target = (s32)(entity->timerAC * 10.0f);
    for (i = 0; i < 10; i++) {
        ClearBit(&child->flags17C, i + 1);
    }
    for (i = step; i < 10; i++) {
        SetBit(&child->flags17C, i + 1);
    }
    if (step == target && step == 5 && !(entity->flagsA14 & 0x80000000)) {
        entity->flagsA14 |= 0x80000000;
        fn_800FE8C0(entity, 1, 1);
    } else if (step == target && step == 10 && !(entity->flagsA14 & 0x40000000)) {
        entity->flagsA14 |= 0x40000000;
        fn_800FE8C0(entity, 1, 2);
    }
}
