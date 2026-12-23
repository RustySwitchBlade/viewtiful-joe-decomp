#include "game.h"

void fn_800FE8D8(GameEntity *, int, int, int, int);

void fn_800614C0(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;

    entity->valueA4 += dt;
    entity->timer7E0 -= dt;
    switch (entity->state92) {
    case 0:
        entity->valueA4 = 0.0f;
        entity->index9C = 0;
        entity->timer7E0 = 30.0f;
    case 1:
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            entity->state92 = 1;
            entity->timer7E0 = 30.0f;
        }
        if (entity->index9C ^= 1) {
            entity->transform.position.z += 5.0f;
        } else {
            entity->transform.position.z -= 5.0f;
        }
        if (entity->timer7E0 <= 0.0f) {
            fn_800FE8D8(entity, 1, 3, 0, 0);
        }
        break;
    }
    entity->value7EC -= dt * 1.8f;
    if (entity->value7EC < -22.0f) {
        entity->value7EC = -22.0f;
    }
    entity->transform.position.y = entity->value7EC * dt + entity->transform.position.y;
}
