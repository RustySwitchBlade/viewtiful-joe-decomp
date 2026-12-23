#include "game.h"
#include "game_entity.h"

extern void (*lbl_80216948[])(GameEntity* entity);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80036B1C(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
u32 fn_8019D630(void);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);

/* Fades the entity out (alpha 8 per frame), then flags it for removal */
void fn_80035744(GameEntity* entity) {
    Game* game = lbl_803381B0;
    f32 step = game->value52484;

    entity->flags7A8 |= 0x10;
    if ((game->flagsAA4 & 0x40000000) && game->value52453) {
        entity->flags8C &= ~4;
    } else {
        entity->flags8C |= 4;
    }
    fn_800E36CC(entity);
    fn_800FE808(entity, step * -3.0f, entity->transform.rotation.y);
    entity->flags7A8 |= 0x20;
    entity->flags8C |= 0x800000;
    fn_80036B1C(entity);
    if (entity->alpha277 <= 8) {
        entity->flags7A8 |= 0x80000000;
    } else {
        entity->alpha277 = (s32)((f32)(s32)entity->alpha277 - step * 8.0f);
    }
}

void fn_80035864(GameEntity* entity) {
    lbl_80216948[entity->state91](entity);
}

void fn_8003589C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity* child;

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
        if (entity->child1064 == NULL) {
            child = fn_8009F3C4(-1, 0x6B707, 0xD9, (fn_8019D630() & 1) | 2, 0xFF, 2, 0.0f,
                                entity->transform.position.x, entity->transform.position.y + 80.0f,
                                entity->transform.position.z, 0xFF, entity->group794);
            if (child != NULL) {
                child->owner1060 = entity;
                entity->child1064 = child;
            }
        }
        break;
    }
}
