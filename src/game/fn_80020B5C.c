#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns toward the target, then throws 1-3 projectiles depending on remaining health */
void fn_80020B5C(GameEntity* entity) {
    GameEntity* child;
    f32 turn;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 0x11, 6);
        entity->transform.rotation.x = 0.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                           entity->transform.rotation.y, 0.10471976f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->valueFAC < (s16)entity->maxFAE / 4) {
            entity->index9C = 3;
        } else if (entity->valueFAC < (s16)entity->maxFAE / 2) {
            entity->index9C = 2;
        } else {
            entity->index9C = 1;
        }
        if (entity->state94 == 0xB2) {
            entity->index9C *= 2;
        }
        fn_80129E1C(entity, 0x12, 1);
        entity->state92++;
    case 3:
        fn_800E348C(entity, 0xB, 0, 0x11, 2);
        child = fn_8009F3C4(-1, 0x16B017, 0x1E, 0, 0xFF, 3.1415927f, entity->transform.position.x,
                            entity->transform.position.y + 80.0f, entity->transform.position.z, 2,
                            entity->value831, entity->group794);
        if (child != NULL) {
            fn_80129E1C(entity, 2, 1);
            child->referenceY = entity->referenceY;
            child->owner7A4 = entity;
            if (entity->transform.rotation.y < 1.5707964f) {
                child->value7B4 = 20.0f;
            } else {
                child->value7B4 = -20.0f;
            }
        }
        entity->state92++;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            if (--entity->index9C != 0) {
                entity->state92 = 3;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        break;
    }
}
