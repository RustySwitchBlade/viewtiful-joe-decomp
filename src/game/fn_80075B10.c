#include "game.h"

void fn_800FE8C0(GameEntity *, s32, s32);

void fn_80075B10(GameEntity *entity)
{
    switch (entity->state92) {
    case 0:
        entity->state92++;
    case 1:
        entity->alpha277 = entity->alpha277 + 9.0f;
        if (entity->alpha277 >= 255.0f) {
            entity->alpha277 = 255;
            entity->state92++;
        }
        entity->value78 += 0.1f;
        entity->value7C += 0.1f;
        entity->scale80 += 0.1f;
        break;
    case 2:
        entity->flags8C &= ~0x10000010;
        entity->flags7A8 &= ~0x10;
        entity->value78 = 1.0f;
        entity->value7C = 1.0f;
        entity->scale80 = 1.0f;
        fn_800FE8C0(entity, 1, 0);
        break;
    }
}
