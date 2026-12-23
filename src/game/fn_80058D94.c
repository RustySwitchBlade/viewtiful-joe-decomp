#include "game.h"

int fn_80129E1C(GameEntity *, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
GameWorldObject *fn_800C503C(int, int, u32, int);
f32 fn_800E9358(GameVec3 *, f32, f32, GameVec3 *);
f32 fn_800E93E8(f32, f32, f32);
GameEntity *fn_8019D610(u32, s32);
s32 fn_8019D630(void);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_8019CAC0(void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);

extern u8 lbl_80217BA0[];

/* Last constant of fn_80058C3C, whose pool is still in the assembly: keeps this pool 8-aligned. */
const f32 lbl_801FAB98[1] __attribute__((section(".rodata"))) = { -3.1415927f };

/*
 * State handler: turns the entity towards the player and moves it along rotation.y, spawning an object each time
 * valueA8 passes 12. Leaves the state when the player is within 10 on z, or on an odd random number each time
 * valueA4 passes flags98 + 30.
 */
void fn_80058D94(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    f32 distance;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 1, 2);
        entity->flags8C &= ~4;
        entity->flags7A8 |= 0x10;
        entity->transform.rotation.x = 0.0f;
        entity->valueA4 = 0.0f;
        entity->valueA8 = 1000.0f;
        entity->state92++;
        /* fall through */
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, entity->transform.rotation.y,
                                                    step * 0.06981317f, &player->transform.position);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * 5.0f, entity->transform.rotation.y);
        distance = player->transform.position.z - entity->transform.position.z;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance <= 10.0f) {
            fn_800FE8C0(entity, 1, 2);
            break;
        }
        entity->valueA4 += step;
        if (entity->valueA4 > entity->flags98 + 30) {
            entity->valueA4 = 0.0f;
            if (fn_8019D630() & 1) {
                fn_800FE8C0(entity, 1, 3);
                break;
            }
        }
        entity->valueA8 += step;
        if (entity->valueA8 > 12.0f) {
            entity->valueA8 = 0.0f;
            fn_80129E1C(entity, 0, 0);
            object = fn_800C503C(0x22E, 1, entity->value84, 0);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position.y = 25.0f;
                object->position90.z = 1.2f;
            }
        }
        break;
    }
}

/*
 * State handler: waits until valueA4 passes 30, then sets rotation.y to 0 or pi and value7EC to 28.8. State 3
 * changes value7EC each frame, turns rotation.x to pi once value7EC is no longer positive, and leaves the state
 * when the entity is at or below referenceY with state7E7 clear.
 */
void fn_80059024(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (entity->state92) {
    case 0:
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->valueA4 += step;
        if (entity->valueA4 > 30.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_80129E1C(entity, 1, 0);
        fn_800E348C(entity, 1, 0, 0x401, 0);
        entity->flags8C |= 4;
        entity->flags7A8 &= ~0x10;
        entity->transform.rotation.x = 0.0f;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->state7E7 = 1;
        entity->flags7E8 = 0x80000100;
        entity->value7EC = 28.8f;
        entity->speed7F0 = 0.0f;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        object = fn_800C503C(0x242, 1, entity->value84, 0);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.y = -10.0f;
            object->position90.z = 1.5f;
        }
        entity->value7AC = 0.07853982f;
        entity->value796 = 0;
        entity->state92++;
        /* fall through */
    case 3:
        fn_800E36CC(entity);
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80217BA0);
        }
        if (entity->value7EC > 0.0f) {
            if (entity->value7EC > 4.0f) {
                entity->value7EC += step * 0.4f;
            } else {
                entity->value7EC += step * 1.6f;
            }
        } else {
            entity->value7EC += step * 1.5999999f;
            entity->flagsD8 |= 4;
            entity->transform.rotation.x += entity->value7AC;
            entity->value7AC += step * 0.005f;
            if (entity->transform.rotation.x > 3.1415927f) {
                entity->transform.rotation.x = 3.1415927f;
            }
            fn_800FE808(entity, step * 0.5f, entity->transform.rotation.y);
        }
        while (entity->transform.rotation.x >= 3.1415927f) {
            entity->transform.rotation.x -= 6.2831855f;
        }
        while (entity->transform.rotation.x <= -3.1415927f) {
            entity->transform.rotation.x += 6.2831855f;
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            object = fn_800C503C(0x242, 1, entity->value84, 0);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position.y = 30.0f;
                object->position90.z = 1.5f;
            }
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}

/*
 * State handler: turns the entity towards 0 or pi, then back again while valueA4 counts to 180, raising
 * angle7B0 from -60 to 0. State 3 lowers angle7B0 again, restores the flags state 0 changed and leaves the state.
 */
void fn_800593B4(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    f32 turn;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0, 0, 1, 2);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
            entity->angle2EC = 3.1415927f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
            entity->angle2EC = 0.0f;
        }
        entity->flags17C &= ~0xF8000000;
        entity->flags17C |= 0x04000000;
        entity->flags8C |= 0x8004;
        entity->flags7A8 &= ~0x10;
        object = fn_800C503C(0x242, 1, entity->value84, 0);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.y = -10.0f;
            object->position90.z = 1.5f;
        }
        entity->angle7B0 = -60.0f;
        entity->valueA4 = 0.0f;
        entity->valueA8 = 0.0f;
        object = fn_800C503C(0x22E, 0, entity->value84, 0);
        entity->objectFE0 = object;
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.y = 20.0f;
            object->value238 = 10.0f;
            object->position90.z = 1.2f;
            object->valueD4 = -1;
        }
        entity->state92++;
        /* fall through */
    case 1:
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.20943952f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f) {
            entity->state92++;
            entity->valueA8 = 0.0f;
            if (entity->transform.rotation.y < 1.5707964f) {
                entity->angle2EC = 3.1415927f;
            } else {
                entity->angle2EC = 0.0f;
            }
        }
        /* fall through */
    case 2:
        fn_800E36CC(entity);
        fn_8019D610(entity->value84, 0)->transform.position.y = entity->angle7B0;
        if (entity->angle7B0 < 0.0f) {
            entity->angle7B0 += 5.0f;
        } else {
            entity->angle7B0 = 0.0f;
        }
        entity->valueA4 += step;
        if (entity->valueA4 > 180.0f) {
            GameVec3 position; /* returned by fn_800067D0, not used */

            object = fn_800C503C(0x242, 1, entity->value84, 0);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position.y = -10.0f;
                object->position90.z = 1.5f;
            }
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, NULL, &position, NULL, 0);
            if (entity->objectFE0 != NULL) {
                fn_8019CAC0(entity->objectFE0);
                entity->objectFE0 = NULL;
            }
            entity->state92++;
        } else if (entity->state92 == 2) {
            entity->valueA8 += step;
            if (entity->valueA8 > 30.0f) {
                entity->state92 = 1;
            }
        }
        break;
    case 3:
        fn_800E36CC(entity);
        fn_8019D610(entity->value84, 0)->transform.position.y = entity->angle7B0;
        entity->angle7B0 -= 5.0f;
        if (entity->angle7B0 < -60.0f) {
            entity->flags8C &= ~4;
            entity->flags8C &= ~0x8000;
            entity->flags7A8 |= 0x10;
            entity->flags17C |= 0xF8000000;
            entity->flags17C &= ~0x04000000;
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}
