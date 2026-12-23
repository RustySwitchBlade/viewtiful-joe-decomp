#include "game.h"
#include "game_entity.h"

typedef struct DamageBox {
    u32 value0;
    GameVec3 offset4;
    GameVec3 vector10;
    GameVec3 size;
    u32 flags28;
    u8 pad2C[0x38 - 0x2C];
} DamageBox;

extern void (*lbl_80225BEC[])(GameEntity *);
extern void (*lbl_80225BF8[])(GameEntity *);
extern const DamageBox lbl_80225C00;
extern const DamageBox lbl_80225C38;
extern const DamageBox lbl_80225C70;

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
u32 fn_8019D630(void);

/* While state95 is 0, moves y by the speed timerB0, which falls to -22 at most, and stops it at referenceY. Then runs
   the kind's handler. */
void fn_800F3E30(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    if (entity->state95 == 0) {
        entity->timerB0 -= step * 1.8f;
        if (entity->timerB0 < -22.0f) {
            entity->timerB0 = -22.0f;
        }
        entity->transform.position.y += entity->timerB0 * step;
        if (entity->transform.position.y < entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->timerB0 = 0.0f;
        }
    }
    lbl_80225BEC[entity->kind90](entity);
}

/* Clears bit 2 of flags8C, passes a box to fn_800DD9A0 if state95 is 0, and calls fn_800FE8C0. */
void fn_800F3EDC(GameEntity *entity)
{
    entity->flags8C &= ~4;
    if (entity->state95 == 0) {
        fn_800DD9A0(entity, &lbl_80225C00);
        entity->flags8C |= 0x2000;
    }
    fn_800FE8C0(entity, 1, entity->state95);
}

/* Runs the handler of state91. */
void fn_800F3F44(GameEntity *entity)
{
    lbl_80225BF8[entity->state91](entity);
}

/*
 * State machine on state92. State 0 creates an object of type 0x3E8 and starts a sound. State 1 passes seven copies of
 * a box, each 70 further in y, to fn_800DD9A0 until valueA4 runs out. Then it goes back to state 0, or calls
 * fn_800FE8C0 once state93 has counted 16 objects.
 */
void fn_800F3F7C(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    DamageBox box;
    u32 i;

    switch (entity->state92) {
    case 0:
        object = fn_800C503C(0x3E8, 1, entity->value84, 0);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->flagsD0 |= 0x4000080;
            object->vector74.y = -1.5707964f;
            if (fn_8019D630() & 1) {
                object->flagsD0 |= 4;
            }
            entity->state93++;
            object->valueD4 = -1;
        }
        fn_80129E1C(entity, 2, 0);
        entity->valueA4 = 10.0f;
        entity->state92++;
    case 1:
        for (i = 0; i < 7; i++) {
            box = lbl_80225C38;
            box.offset4.y += i * 70.0f;
            fn_800DD9A0(entity, &box);
        }
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            if (entity->state93 < 16) {
                entity->state92 = 0;
            } else {
                fn_800FE8C0(entity, 2, entity->state95);
            }
        }
        break;
    }
}

/* The same with an object of type 0x3E9, a second sound, boxes offset in -z, and 6 objects. */
void fn_800F4174(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    DamageBox box;
    u32 i;

    switch (entity->state92) {
    case 0:
        object = fn_800C503C(0x3E9, 1, entity->value84, 0);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->flagsD0 |= 0x4000080;
            if (fn_8019D630() & 1) {
                object->flagsD0 |= 2;
            }
            entity->state93++;
            object->vector74.y = -1.5707964f;
            object->valueD4 = -1;
        }
        fn_80129E1C(entity, 4, 0);
        fn_80129E1C(entity, 5, 0);
        entity->valueA4 = 10.0f;
        entity->state92++;
    case 1:
        for (i = 0; i < 7; i++) {
            box = lbl_80225C70;
            box.offset4.z -= i * 70.0f;
            fn_800DD9A0(entity, &box);
        }
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            if (entity->state93 < 6) {
                entity->state92 = 0;
            } else {
                fn_800FE8C0(entity, 2, entity->state95);
            }
        }
        break;
    }
}
