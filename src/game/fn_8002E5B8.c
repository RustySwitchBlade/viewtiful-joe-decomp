#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_80031868(GameEntity* entity, f32 value);
void fn_80032CB8(GameEntity* entity);
void fn_8002DDA0(GameEntity* entity, int a, int b);
int fn_80031A20(GameEntity* entity);
f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_80032020(GameEntity* entity);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80032040(GameEntity* entity);

void fn_8002E5B8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    f32 turn;
    f32 limit;

    fn_80031868(entity, 0.0f);
    entity->flags7A8 &= ~0x10;
    if (!(entity->flags9B6 & 1)) {
        entity->state830 = 0;
    }
    switch (entity->state92) {
    case 0:
        fn_80032CB8(entity);
        entity->flags7A8 &= ~0x100;
        if (entity->transform.position.y < 550.0f) {
            fn_8002DDA0(entity, 1, 2);
            break;
        }
        if (fn_80031A20(entity) != 0) {
            break;
        }
    case 1:
        entity->angle2EC = fn_80032E28(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        if (ABS(turn) < 0.10471976f) {
            fn_800E348C(entity, 0, 0, 1, 4);
            entity->state92 = 3;
        } else {
            fn_800E348C(entity, 1, 0, 5, 2);
            entity->state92 = 2;
        }
        entity->valueA4 = 0.0f;
    case 2:
        fn_800E36CC(entity);
        entity->angle2EC = fn_80032E28(entity);
        limit = step * 0.10471976f;
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, limit);
        if (ABS(turn) < limit) {
            fn_800E348C(entity, 0, 0, 1, 4);
            entity->state92 = 3;
        } else {
            entity->transform.rotation.y += turn;
            while (entity->transform.rotation.y >= 3.1415927f) {
                entity->transform.rotation.y -= 6.2831855f;
            }
            while (entity->transform.rotation.y <= -3.1415927f) {
                entity->transform.rotation.y += 6.2831855f;
            }
        }
        if ((entity->valueA4 += step) >= 24.0f) {
            entity->valueA4 = 0.0f;
            fn_80032020(entity);
        }
        break;
    case 3:
        fn_800E36CC(entity);
        if ((entity->valueA4 += step) >= 24.0f) {
            entity->valueA4 = 0.0f;
            fn_80032020(entity);
        }
        break;
    }
}

void fn_8002E8A8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
    default:
        fn_800E348C(entity, 1, 0, 1, 2);
        entity->angle2EC = fn_80032E28(entity);
        entity->valueA4 = 0.0f;
        entity->state92 = 1;
    case 1:
        break;
    }
    if (*(f32*)((u8*)entity + 0xF4) == 0.0f || *(f32*)((u8*)entity + 0xF4) == 18.0f) {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_80129E1C(entity, 0x2C, 0);
        } else {
            fn_80129E1C(entity, 0x25, 0);
        }
    }
    fn_800E36CC(entity);
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    if (entity->flags174 & 4) {
        fn_8002DDA0(entity, 1, 6);
        return;
    }
    fn_800FE808(entity, step * 5.0f, entity->transform.rotation.y);
    if (entity->flags174 & 0x10000) {
        fn_80032040(entity);
    }
}
