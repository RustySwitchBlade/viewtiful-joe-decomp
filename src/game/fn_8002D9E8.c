#include "game.h"
#include "game_entity.h"

void fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
void fn_800E36CC(void* object);

void fn_8002D9E8(GameEntity* entity) {
    Game* game = lbl_803381B0;

    u32 flags = entity->flags7A8;
    entity->valueA4 += game->value52484;
    entity->flags7A8 = flags | 0x10;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 5, 0, 0x80000001, 0);
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        entity->state92++;
        /* fall through */
    case 2:
        if (entity->valueA4 > 30.0f) {
            entity->flags7A8 |= 0x80000000;
        } else {
            entity->alpha277 = (s32)((30.0f - entity->valueA4) / 30.0f * 100.0f);
        }
        break;
    }
}
