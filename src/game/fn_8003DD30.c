#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E36CC(void* object);
f32 cosf(f32 x);
f32 sinf(f32 x);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Flies off sideways and up, weaving, until out of the play area */
void fn_8003DD30(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x80000004, 0, 1, 3);
        entity->valueA4 = 0.0f;
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0, 0);
        } else {
            fn_80129E1C(entity, 1, 0);
        }
        entity->state93 = 0;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y - 1.5707964f, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        entity->transform.position.z += cosf(entity->value7B4) * 4.0f * step;
        entity->value7B4 += step * 0.04f;
        if ((entity->transform.position.x += 10.0f) >= 200.0f) {
            entity->transform.position.x = 200.0f;
        }
        entity->angle7B0 += step * 0.4f;
        while (entity->angle7B0 >= 3.1415927f) {
            entity->angle7B0 -= 6.2831855f;
        }
        while (entity->angle7B0 <= -3.1415927f) {
            entity->angle7B0 += 6.2831855f;
        }
        entity->transform.position.y += sinf(entity->angle7B0) * 1.1f;
        if ((entity->transform.position.y += 4.0f) >= 200.0f) {
            entity->transform.position.y = 200.0f;
        }
        entity->timerAC += step;
        if (entity->transform.position.x >= 200.0f && entity->transform.position.y >= 200.0f) {
            if (lbl_803381B0->flagsAAC & 0x20000000) {
                fn_800FE8C0(entity, 1, 2);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}
