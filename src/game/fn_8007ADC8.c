#include "game.h"

/* The game's flag words at 0xA90, indexed by bit number. */
typedef struct FlagWords {
    u8 pad0[0xA90];
    u32 flagsA90[2];
} FlagWords;

#define FLAGS ((FlagWords *)lbl_803381B0)

void fn_800A28EC(GameEntity *entity, int a);
void fn_800A3E60(GameEntity *entity, const void *table, int count);
void fn_800A3EB0(GameEntity *entity);
void fn_800A402C(GameEntity *entity);
void fn_800DD4C4(GameEntity *entity);
f64 fn_801B5398(f64 angle);

extern f32 lbl_80338118;
extern const u8 lbl_8021A730[];
extern const u8 lbl_8021A768[];
extern void (*lbl_8021A7A0[])(GameEntity *);

/* The entity's update: runs the handler for kind90 while mode15B is 0 and ends in fn_800A402C if bit 0x80000000 of
   flags7A8 is set. Otherwise it clears bit 0x1000 of flagsD0 on one of objectFE0 and objectFE4 and sets it on the
   other, by the game's flag bit number state95 (or bit 0x2000 of flagsA90[0] with bit 0x40000000 of flagsA14), and
   moves the cleared object's valueB4 and two of the entity's own value274-276 with the sine of timerB0. */
void fn_8007ADC8(GameEntity *entity)
{
    GameWorldObject *object;

    lbl_80338118 = lbl_803381B0->value52484;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        lbl_8021A7A0[entity->kind90](entity);
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_800A402C(entity);
        return;
    }
    if (((FLAGS->flagsA90[0] & 0x2000) && (entity->flagsA14 & 0x40000000)) ||
        (FLAGS->flagsA90[entity->state95 >> 5] & (0x80000000 >> (entity->state95 & 31)))) {
        object = entity->objectFE0;
        if (object != NULL) {
            object->flagsD0 |= 0x1000;
        }
        object = entity->objectFE4;
        if (object != NULL) {
            object->flagsD0 &= ~0x1000;
            object->valueB4 = fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 64.0 + 128.0;
            entity->flags8C |= 0x10;
            entity->value274 = 128.0 - fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 96.0;
            entity->value275 = 128.0 - fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 96.0;
            entity->value276 = 255;
        }
    } else {
        object = entity->objectFE0;
        if (object != NULL) {
            object->flagsD0 &= ~0x1000;
            object->valueB4 = fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 64.0 + 128.0;
            entity->flags8C |= 0x10;
            entity->value274 = 255;
            entity->value275 = 128.0 - fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 96.0;
            entity->value276 = 128.0 - fn_801B5398(entity->timerB0 * 3.1415927f / 180.0f) * 96.0;
        }
        object = entity->objectFE4;
        if (object != NULL) {
            object->flagsD0 |= 0x1000;
        }
    }
    if ((FLAGS->flagsA90[0] & 0xC000) == 0x8000 &&
        !(FLAGS->flagsA90[entity->state95 >> 5] & (0x80000000 >> (entity->state95 & 31)))) {
        if (entity->flagsA14 & 0x20000000) {
            fn_800A3E60(entity, lbl_8021A768, 1);
        } else {
            fn_800A3E60(entity, lbl_8021A730, 1);
        }
    }
    fn_800A3EB0(entity);
    fn_800DD4C4(entity);
}
