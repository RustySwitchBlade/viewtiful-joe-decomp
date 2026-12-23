#include "game.h"

s32 fn_80005378(s32, s32, f32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800A0740(GameEntity *entity, int a);
void fn_800A270C(GameEntity *entity, int amount);
void fn_800A28EC(GameEntity *entity, int a);
void fn_800A402C(GameEntity *entity);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800DD4C4(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8019BF80(int a);
u32 fn_8019D630(void);

extern void (*lbl_8021F4E0[])(GameEntity *);
extern void (*lbl_8021F4FC[])(GameEntity *);
extern const u8 lbl_8021F508[];
extern const u8 lbl_8021F540[];
extern const u8 lbl_8021F578[];
extern const u8 lbl_8021F5B0[];

/* The entity's update: runs the handler for kind90 unless mode15B or bit 0x2000 of flagsA80 is set, then ends in
   fn_800A402C if bit 31 of flags7A8 is set and in fn_800DD4C4 otherwise. */
void fn_800C0EBC(GameEntity *entity)
{
    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021F4E0[entity->kind90](entity);
        } else {
            entity->state830 = 0;
        }
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_800A402C(entity);
        return;
    }
    if (!(entity->flags7A8 & 0x10)) {
        fn_800DD9A0(entity, lbl_8021F508);
        fn_800DD9A0(entity, lbl_8021F540);
    }
    fn_800DD4C4(entity);
}

/* While value6EA is set: calls fn_800A270C and, once valueFAC is 0 or less, changes the entity's state. */
void fn_800C0FC0(GameEntity *entity)
{
    if (entity->value6EA != 0) {
        fn_800A270C(entity, 0x64);
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 3, 0);
        }
    }
}

/* Sets the entity's first values, countA2 to 0 or 1 at random, and changes its state. */
void fn_800C1018(GameEntity *entity)
{
    fn_800DD9A0(entity, lbl_8021F578);
    fn_800DD9A0(entity, lbl_8021F5B0);
    entity->flags8C |= 0x10000;
    fn_800A0740(entity, 0xBB8);
    entity->value2E8 = 500.0f;
    entity->valueA8 = 0.0f;
    entity->countA2 = fn_8019D630() & 1;
    fn_800FE8C0(entity, 1, 0);
}

void fn_800C10A8(GameEntity *entity)
{
    lbl_8021F4FC[entity->state91](entity);
}

/* Raises the entity by 0.5 per call until it is 110 higher, then creates two 0x128 objects and changes the
   entity's state. */
void fn_800C10E0(GameEntity *entity)
{
    GameWorldObject *object;

    switch (entity->state92) {
    case 0:
        entity->valueA4 = 0.0f;
        entity->angle7B0 = entity->transform.position.y;
        entity->flags7A8 |= 0x10;
        fn_80005378(2, 0x96, 12.0f);
        fn_8019BF80(5);
        fn_80129E1C(entity, 0, 0);
        entity->state92++;
        /* fall through */
    case 1:
        entity->transform.position.y += 0.5f;
        if (entity->transform.position.y >= entity->angle7B0 + 110.0f) {
            entity->angle7B0 += 110.0f;
            entity->flags7A8 &= ~0x10;
            object = fn_800C503C(0x128, 1, entity->value84, 0);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->value238 = 40.0f;
                object->vector58.y = 0.5f;
                object->value9C = 0.04f;
                object->valueD4 = 0x32;
            }
            object = fn_800C503C(0x128, 1, entity->value84, 0);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->position.y = 20.0f;
                object->value238 = 40.0f;
                object->flagsD0 |= 4;
                object->vector58.y = -0.5f;
                object->value9C = 0.04f;
                object->valueD4 = 0x32;
            }
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}

/* Lets the entity fall to referenceY. Creates two 0x342 objects each time timerAC reaches 40 and five entities,
   150 apart in z (countA2 picks the direction), then changes the entity's state when valueA8 reaches 600. */
void fn_800C1288(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    GameEntity *spawned;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        entity->value7EC -= step * 1.8f;
        if (entity->value7EC < -22.0f) {
            entity->value7EC = -22.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
    }
    if (entity->transform.position.y < entity->referenceY) {
        entity->value260 = entity->referenceY;
        entity->transform.position.y = entity->referenceY;
        entity->flags7E8 = 0;
        entity->value7EC = 0.0f;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 0;
    }
    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->angle7B0 = entity->transform.position.y;
        /* fall through */
    case 1:
        entity->timerAC += step;
        if (entity->timerAC >= 40.0f) {
            object = fn_800C503C(0x342, 1, entity->value84, 1);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->position90.z = 0.3f;
                object->value10B = 4;
                object->vector58.y = 1.5f;
                object->vector58.z = -1.5f;
                object->value9C = 0.04f;
                object->valueD4 = 0x32;
            }
            object = fn_800C503C(0x342, 1, entity->value84, 2);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->position90.z = 0.3f;
                object->value10B = 4;
                object->vector58.y = 1.5f;
                object->vector58.z = 1.5f;
                object->flagsD0 |= 4;
                object->value9C = 0.04f;
                object->valueD4 = 0x32;
            }
            entity->timerAC = 0.0f;
            fn_80129E1C(entity, 1, 0);
        }
        if (entity->countA0 < 5) {
            entity->valueA8 += step;
            if (entity->valueA8 >= 5.0f) {
                if (entity->countA2 != 0) {
                    spawned = fn_8009F3C4(-1, 0x1016B707, 0xDB, 1, 4, 0.0f, entity->transform.position.x + 500.0f,
                                          entity->transform.position.y - 500.0f,
                                          entity->transform.position.z + 300.0f - (f32)entity->countA0 * 150.0f, 0x202, 0xFF, 0);
                } else {
                    spawned = fn_8009F3C4(-1, 0x1016B707, 0xDB, 1, 4, 0.0f, entity->transform.position.x + 500.0f,
                                          entity->transform.position.y - 500.0f,
                                          entity->transform.position.z - 300.0f + (f32)entity->countA0 * 150.0f, 0x202, 0xFF, 0);
                }
                if (spawned != NULL) {
                    spawned->value7D8 = entity->countA0;
                    spawned->value7D9 = entity->countA2;
                    spawned->value7C4 = 0.0f;
                    spawned->value7C8 = 0.0f;
                    spawned->value7CC = 0.0f;
                }
                entity->valueA8 = 0.0f;
                entity->countA0++;
            }
        }
        entity->valueA8 += step;
        if (entity->valueA8 >= 600.0f) {
            fn_800FE8C0(entity, 1, 2);
        }
        break;
    }
}
