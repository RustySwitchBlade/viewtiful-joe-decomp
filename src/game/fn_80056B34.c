#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800DD14C(GameEntity* entity, GameVec3* offset, f32* height, u32* value, s32 refresh);
f32 fn_800E9F74(int mode, f32 value);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E36CC(void* object);

/* Counts valueA4 down, sets angle7B0 (used here as a y speed) from the height at an offset ahead, then turns
   toward the player and moves until y falls below referenceY + 40. */
void fn_80056B34(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 1, 2);
        entity->valueA4 = 6.0f;
        entity->state92++;
    case 1:
        if (entity->valueA4 <= 0.0f) {
            GameVec3 offset;
            f32 height;
            u32 value;

            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 80.0f;
            fn_800DD14C(entity, &offset, &height, &value, 0);
            entity->angle7B0 = height * 0.125f;
            if (entity->angle7B0 < 20.0f) {
                entity->angle7B0 = 20.0f;
            }
            if (player->kind90 == 1 && player->state91 == 5) {
                entity->angle7B0 += 5.0f;
            }
            entity->state92++;
        } else {
            entity->valueA4 = fn_800E9F74(2, entity->valueA4 - dt);
        }
        break;
    case 2: {
        f32 fall;

        entity->value7EC = dt * 1.8f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, dt * 0.034906585f);
        fall = dt * 2.0f;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, dt * 8.0f, entity->transform.rotation.y);
        entity->transform.position.y += entity->angle7B0 * dt;
        entity->angle7B0 -= fall;
        if (entity->transform.position.y < entity->referenceY + 40.0f) {
            fn_800FE8C0(entity, 1, 0);
            entity->transform.position.y = entity->referenceY + 40.0f;
        }
        break;
    }
    }
    fn_800E36CC(entity);
}
