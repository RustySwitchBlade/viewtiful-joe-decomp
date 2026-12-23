#include "game.h"

f32 sinf(f32);
f32 cosf(f32);

void fn_800898B4(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;

    entity->value7AC = dt * 0.05f + entity->value7AC;
    while (entity->value7AC >= 3.1415927f) {
        entity->value7AC -= 6.2831855f;
    }
    while (entity->value7AC <= -3.1415927f) {
        entity->value7AC += 6.2831855f;
    }
    entity->transform.position.x = cosf(entity->value7AC) * 100.0f * dt + cosf(3.1415927f) * 100.0f * 0.5f;
    entity->transform.position.z = sinf(entity->value7AC) * 100.0f * dt - sinf(3.1415927f) * 100.0f * 0.5f;
}
