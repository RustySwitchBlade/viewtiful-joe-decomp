#include "game.h"
#include "game_entity.h"

void fn_800A1B68(GameEntity* entity);
f32 fn_800E9F74(f32 value, int mode);

void fn_8002D43C(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameEntity* other;

    switch (entity->state92) {
    case 0:
        entity->timer7DC = 0.0f;
        entity->flags8C &= 0xFFFF6FFB;
        fn_800A1B68(entity);
        entity->valueA18 = 2;
        entity->flags7A8 |= 0x10;
        entity->timerAC = 0.0f;
        if (entity->state95 == 0) {
            other = entity->handleB28;
            other->flags8C &= 4;
            other->alpha277 = entity->alpha277;
        }
        entity->state92++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - step, 2)) <= 0.0f) {
            entity->timerAC = 10.0f;
            entity->state92++;
        }
        break;
    case 11:
        entity->flags8C &= 0xFFFF6FFF;
        entity->flags7A8 |= 0x80000000;
        break;
    }
}
