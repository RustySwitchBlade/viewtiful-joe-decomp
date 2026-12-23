#include "game.h"

void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800F2C58(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->valueA4 = 36.0f;
        entity->valueA8 = 0.0f;
        entity->transform.rotation.x = 1.5707964f;
        entity->state92++;
    case 1:
        entity->valueA8 -= dt * 0.9f;
        entity->transform.position.y = entity->valueA8 * dt + entity->transform.position.y;
        entity->valueA4 -= dt;
        if (entity->valueA4 <= 0.0f) {
            entity->value7AC = -2.7488937f;
            entity->target7B8.x = 0.25f;
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}
