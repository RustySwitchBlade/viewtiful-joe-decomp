#include "game.h"
#include "game_entity.h"

void fn_800A39E0(GameEntity* entity);
f32 fn_800E9F74(f32 value, int mode);

void fn_8001E9A8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->flags8C &= 0xFFFF6FFB;
        entity->flags7A8 |= 0x10;
        entity->valueA4 = 0.0f;
        fn_800A39E0(entity);
        entity->flag7D0 = 0;
        entity->state92++;
        /* fall through */
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2)) <= 0.0f) {
            entity->valueA4 = 10.0f;
            entity->state92++;
        }
        break;
    case 11:
        entity->flags8C &= 0xFFFF6FFF;
        entity->flags7A8 |= 0x80000000;
        break;
    }
}
