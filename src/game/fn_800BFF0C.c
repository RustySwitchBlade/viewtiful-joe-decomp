#include "game.h"
#include "game_entity.h"

/* The table fn_800DD9A0 takes. */
typedef struct HitBox {
    s32 id;
    GameVec3 position;
    GameVec3 rotation;
    GameVec3 size;
    u32 flags;
    s32 value2C;
    u8 power;
    u8 pad31[3];
    u32 value34;
} HitBox;

void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *, f32, f32);
int fn_80129E1C(GameEntity *, int, int);
void fn_800FE8C0(GameEntity *, s32, s32);
GameWorldObject *fn_800A1FE0(GameEntity *, GameVec3 *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
s32 fn_800A1DF8(GameEntity *, GameWorldObject *, s32);
s32 fn_80129D10(s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

extern u8 lbl_8021F48C[];

/* Steps through state92: 0 and 1 count valueA4 up to 40 times value7D8, 2 sets the position (z is 700 past the
   player's) and rotation, and 3 moves the entity with fn_800FE808 and sets bit 31 of flags7A8 once state2C0 is set or
   timerAC reaches 150. Every call then cycles countA2 and its bit in flags17C, as fn_800BF5DC does. */
void fn_800BFF0C(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fallthrough */
    case 1:
        entity->valueA4 += dt;
        if (entity->valueA4 >= entity->value7D8 * 40.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->value7D9 != 0) {
            entity->transform.position.x = 0.0f;
            entity->transform.position.y = entity->value7D8 * 100.0f + 60.000004f;
            entity->transform.position.z = player->transform.position.z + 700.0f;
            entity->transform.rotation.x = 0.0f;
            entity->transform.rotation.y = GAME_PI;
            entity->transform.rotation.z = 0.0f;
        } else {
            entity->transform.position.x = 0.0f;
            entity->transform.position.y = -60.000004f - entity->value7D8 * 100.0f + 500.0f;
            entity->transform.position.z = player->transform.position.z + 700.0f;
            entity->transform.rotation.x = 0.0f;
            entity->transform.rotation.y = GAME_PI;
            entity->transform.rotation.z = 0.0f;
        }
        entity->flags8C &= ~0x9000;
        entity->flags8C |= 0x700;
        entity->flags8C &= ~0x10;
        entity->flags7A8 &= ~0x10;
        entity->alpha277 = 0xFF;
        entity->value7EC = 20.0f;
        entity->speed7F0 = 15.0f;
        entity->state2C0 = 0;
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 0, 1);
        entity->state92++;
        /* fallthrough */
    case 3:
        fn_800FE808(entity, entity->speed7F0 * dt, entity->transform.rotation.y);
        fn_800DD9A0(entity, lbl_8021F48C);
        entity->timerAC += dt;
        if (entity->state2C0 != 0 || entity->timerAC >= 150.0f) {
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }

    entity->timerB0 += dt;
    if (entity->timerB0 >= 1.0f) {
        entity->countA2++;
        if (entity->countA2 > 2) {
            entity->countA2 = 0;
        }
        if (entity->countA2 == 1) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C |= 0x20000000;
            entity->flags17C &= ~0x10000000;
        } else if (entity->countA2 == 2) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C |= 0x10000000;
        } else {
            entity->flags17C |= 0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C &= ~0x10000000;
        }
        entity->timerB0 = 0.0f;
    }
}

/* Sets bit 4 of flags7A8 and calls fn_800FE8C0 with (3, 0) if state95 is 1, with (1, 2) otherwise. */
void fn_800C0264(GameEntity *entity)
{
    entity->flags7A8 |= 0x10;
    if (entity->state95 == 1) {
        fn_800FE8C0(entity, 3, 0);
        return;
    }
    fn_800FE8C0(entity, 1, 2);
}

/* state92 0: makes objectFE0 with fn_800A1FE0 or, if state93 is 0, fn_800A2080. state92 1: sets the top bit of flags7A8
 * once fn_800A1DF8 returns non-zero for that object (state93 set) or valueA4 reaches 9 (state93 clear); while
 * valueA4 is below 9 and value796 is 0 it calls fn_800FE970 for the player. After its initialiser, box is only written
 * to (its size.x), as in the original. */
void fn_800C02B4(GameEntity *entity)
{
    HitBox box = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f }, 1, 8, 10, { 0, 0, 0 }, 0 };
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x9004;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->state93 = 1;
        }
        if (entity->state93 != 0) {
            object = fn_800A1FE0(entity, NULL);
            fn_80129D10(0, 0xB3);
        } else {
            object = fn_800A2080(entity, NULL);
            fn_80129D10(0, 0x70);
        }
        if (object == NULL) {
            entity->flags7A8 |= 0x80000000;
        }
        entity->objectFE0 = object;
        entity->valueA4 = 0.0f;
        entity->value796 = 0;
        entity->state92++;
        break;
    case 1:
        if (entity->state93 != 0) {
            if (fn_800A1DF8(entity, entity->objectFE0, 1) != 0) {
                entity->objectFE0 = NULL;
                entity->flags7A8 |= 0x80000000;
            }
        } else {
            entity->valueA4 += dt;
            if (entity->valueA4 < 9.0f) {
                if (entity->value796 == 0) {
                    box.size.x = 50.0f;
                    fn_800FE970(player, entity, 0, NULL, 50.0f, 0x22800, 10);
                }
            } else {
                entity->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}
