#include "game.h"
#include "game_entity.h"

void fn_80036B1C(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
u32 fn_8019D630(void);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
void fn_80148914(int id, const GameVec3* position, int a, int b, f32 size, f32 c);

void fn_80035B40(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    fn_80036B1C(entity);
    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, 0.5235988f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state92) {
    case 0:
        entity->valueA8 = 30.0f;
        entity->flags7A8 = (entity->flags7A8 | 0x20) & ~1;
        entity->flags8C = (entity->flags8C & 0xFEFF08FF) | 0x800000;
        entity->value7AC = (entity->position184.x - entity->value7AC) / 30.0f;
        entity->angle7B0 = (entity->position184.y - entity->angle7B0) / 30.0f;
        entity->value7B4 = (entity->position184.z - entity->value7B4) / 30.0f;
        fn_800A42C4(entity, 0x2C, 0, 0, 0);
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if ((entity->valueA8 -= step) < 1.0f) {
            entity->state92++;
            break;
        }
        entity->value7B4 = (entity->transform.position.z - player->transform.position.z) / entity->valueA8;
        entity->transform.position.x -= entity->value7AC * step;
        entity->transform.position.y -= entity->angle7B0 * step;
        entity->transform.position.z -= entity->value7B4 * step;
        break;
    case 2:
        entity->transform.position.z += (player->transform.position.z - entity->transform.position.z) / 40.0f * step;
        break;
    }
}

void fn_80035D78(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    fn_80036B1C(entity);
    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, 0.5235988f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state92) {
    case 0:
        entity->value7AC = (entity->position184.x - entity->value7AC) / 30.0f;
        entity->valueA4 = (f32)(s32)entity->alpha277 / entity->valueA4;
        entity->angle7B0 = (entity->position184.y - entity->angle7B0) / 30.0f;
        entity->value7B4 = (entity->position184.z - entity->value7B4) / 30.0f;
        entity->flags7A8 |= 0x20;
        entity->flags8C |= 0x800000;
        fn_800A42C4(entity, 0x2C, 0, 0, 0);
        entity->state92++;
    case 1:
        entity->transform.position.x -= entity->value7AC * step;
        entity->transform.position.y -= entity->angle7B0 * step;
        entity->transform.position.z -= entity->value7B4 * step;
        fn_800E36CC(entity);
        if ((entity->valueA8 -= step) < 0.0f) {
            entity->state92++;
            *(GameVec3*)&entity->value7AC = entity->vector19C;
            entity->angle7B0 += 100.0f;
            entity->timerAC = 160 / entity->alpha277;
        }
        break;
    case 2:
        entity->timerAC = 160 / entity->alpha277 + 2;
        fn_80148914(0x248, (GameVec3*)&entity->value7AC, 0xFE, 0x10, entity->timerAC, 3.0f);
        fn_80148914(0x248, (GameVec3*)&entity->value7AC, 0xFE, 0x10, entity->timerAC, 6.0f);
        if ((f32)(s32)entity->alpha277 <= entity->valueA4) {
            entity->flags7A8 |= 0x80000000;
        } else {
            entity->alpha277 = (s32)((f32)(s32)entity->alpha277 - entity->valueA4 * step);
        }
        break;
    }
}
