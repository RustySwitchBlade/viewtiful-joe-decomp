#include "game_entity.h"

void* memset();
void* fn_800E6EAC(int a, int b, int c, int d, int e, GameEntity* owner, f32 x, f32 y, f32 z, f32 w);
void fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
void fn_801A8D30(GameEntity* entity, f32 value);

void fn_8002D5A0(GameEntity* entity) {
    memset(&entity->flags17C, 0, 8);
    entity->flags17C |= 0x1EE40;
    if (entity->state95 == 0) {
        if (entity->state94 == 0xB5) {
            entity->handleB28 = fn_800E6EAC(-1, 7, 9, 0, 0, entity, 0.0f, 0.0f, 0.0f, 0.0f);
        } else {
            entity->handleB28 = fn_800E6EAC(-1, 7, 0, 0, 0, entity, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        fn_800A42C4(entity, 0, 0, 0x80000001, 0);
        fn_801A8D30(entity, 1.9f);
    }
}
