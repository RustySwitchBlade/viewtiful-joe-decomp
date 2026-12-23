#include "game.h"

/* The game's flag words at 0xA90, indexed by bit number. */
typedef struct FlagWords {
    u8 pad0[0xA90];
    u32 flagsA90[2];
} FlagWords;

#define FLAGS ((FlagWords *)lbl_803381B0)

void fn_800A3F44(GameEntity *entity, s32);
s32 fn_80129E1C(GameEntity *entity, s32, s32);
void fn_800FE8C0(GameEntity *entity, s32, s32);

extern f32 lbl_80338118;

/* Sets the entity's angle timerB0 from the frame counter: 40 degrees a frame if the game's flag bit number state95 is
   set, otherwise 4. While bit 0x2000 of flagsA90[0] is set, bit 0x40000000 of flagsA14 chooses instead: 40 degrees a
   frame, or a fixed 270. */
void fn_8007B278(GameEntity *entity)
{
    if (FLAGS->flagsA90[0] & 0x2000) {
        if (entity->flagsA14 & 0x40000000) {
            entity->timerB0 = lbl_803381B0->frameCount * 40 % 360;
        } else {
            entity->timerB0 = 270.0f;
        }
    } else if (FLAGS->flagsA90[entity->state95 >> 5] & (0x80000000 >> (entity->state95 & 31))) {
        entity->timerB0 = lbl_803381B0->frameCount * 40 % 360;
    } else {
        entity->timerB0 = lbl_803381B0->frameCount * 4 % 360;
    }
}

/* In state 0: clears state830, calls fn_800A3F44, sets the game's flag bit number state95 (or, without bit 0x40000000 of
   flagsA14, bit 0x4000 of flagsA90[0]) and calls fn_80129E1C. In state 1: turns timerB0 by 40 degrees a frame and, once
   valueA4 has counted up to 60, calls fn_800FE8C0(entity, 1, 0). */
void fn_8007B368(GameEntity *entity)
{
    switch (entity->state92) {
    case 0:
        entity->state830 = 0;
        fn_800A3F44(entity, 1);
        if (entity->flagsA14 & 0x40000000) {
            FLAGS->flagsA90[entity->state95 >> 5] |= 0x80000000 >> (entity->state95 & 31);
            fn_80129E1C(entity, 0, 0);
        } else {
            FLAGS->flagsA90[0] |= 0x4000;
            fn_80129E1C(entity, 1, 0);
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 1:
        /* Both branches are the same; the original tests the bit and then doesn't use the result. */
        if (entity->flagsA14 & 0x40000000) {
            entity->timerB0 = lbl_803381B0->frameCount * 40 % 360;
        } else {
            entity->timerB0 = lbl_803381B0->frameCount * 40 % 360;
        }
        entity->valueA4 += lbl_80338118;
        if (entity->valueA4 >= 60.0f) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
