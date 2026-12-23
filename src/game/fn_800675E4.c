#include "game.h"
#include "game_entity.h"

extern f32 lbl_80338110;
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_80067D0C(GameEntity *entity);
void fn_80067DD0(GameEntity *entity);
void fn_80067FD8(GameEntity *entity, s32 state);
void fn_80068020(GameEntity *entity, s32 noShot);
void fn_80068610(GameEntity *entity, f32, f32);
s32 fn_80068FE4(void *thing);
s32 fn_8019D630(void);
void fn_800FE8C0(GameEntity *entity, s32, s32);

/* Placeholder: fn_800672E4's last constant. This file's pool holds a double, so its section starts 8-aligned, at
   0x801FB8C0. */
const f32 lbl_801FB8C0 __attribute__((section(".rodata"))) = 200.0f;

/*
 * Calls fn_80067FD8 at once while the entity is less than 100 above referenceY. Otherwise, unless flag 0x08000000 is
 * set, it turns rotation.x: towards lbl_802C6280 within a limited range once mode9B4 is above 2, and towards a fixed
 * angle before that. state92 then sets flags, waits for flag 0x01000000 and calls fn_80068020 until the timer ends or
 * one of the other end conditions holds.
 */
void fn_800675E4(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 angle;

    if (entity->transform.position.y < entity->referenceY + 100.0f) {
        fn_80067FD8(entity, 0);
        return;
    }
    fn_80067DD0(entity);
    if (entity->mode9B4 > 2) {
        if (!(entity->flagsA14 & 0x08000000)) {
            angle = fn_800E9124(&entity->transform.position, &player->transform.position);
            if (entity->transform.position.z > player->transform.position.z) {
                angle = 3.1415927f - angle;
            }
            while (angle >= 3.1415927f) {
                angle -= 6.2831855f;
            }
            while (angle <= -3.1415927f) {
                angle += 6.2831855f;
            }
            if (angle > 0.0f) {
                angle = 0.0f;
            }
            if (angle < -0.69813174f) {
                angle = -0.69813174f;
            }
            entity->transform.rotation.x +=
                fn_800E9408(entity->transform.rotation.x, -angle, lbl_80338110 * 0.013962635f);
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
        }
    } else if (!(entity->flagsA14 & 0x08000000)) {
        entity->transform.rotation.x +=
            fn_800E9408(entity->transform.rotation.x, 0.69813174f, lbl_80338110 * 0.017453292f);
        while (entity->transform.rotation.x >= 3.1415927f) {
            entity->transform.rotation.x -= 6.2831855f;
        }
        while (entity->transform.rotation.x <= -3.1415927f) {
            entity->transform.rotation.x += 6.2831855f;
        }
    }
    fn_80068610(entity, 0.0f, 0.5f);
    switch (entity->state92) {
    case 0:
        entity->flagsA14 |= 0x04000000;
        if (entity->state94 == 0x97) {
            entity->flagsA14 |= 0x01000000;
        }
        entity->mode9B4 = 0;
        entity->valueA4 = 0.0f;
        entity->timerA00 = 0.0f;
        entity->state92++;
        break;
    case 1:
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 180.0f) {
            fn_80067FD8(entity, 0);
        } else if ((entity->flagsA14 & 0x01000000) && entity->valueA4 >= 0.0f) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        fn_80068020(entity, 0);
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 > 120.0f || fn_80068FE4(entity) != 0 ||
            ((lbl_803381B0->flagsAA4 & 0x40000000) && entity->mode9BA > 4)) {
            fn_80067FD8(entity, 0);
        }
        break;
    }
}

void fn_80067998(GameEntity *entity)
{
    s8 swing;

    fn_80067D0C(entity);
    fn_80067DD0(entity);
    fn_80068610(entity, 0.0f, 0.5f);
    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->valueA4 = 0.0f;
        break;
    case 1:
        swing = (s8)fn_8019D630() % 20;
        entity->transform.rotation.z = (f32)swing * 3.1415927f / 180.0f;
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 5.0f) {
            entity->transform.rotation.z = 0.0f;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 10.0f) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
