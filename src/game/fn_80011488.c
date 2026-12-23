#include "game_entity.h"

void fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800E36CC(void* object);

void fn_80011488(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x44, 0, 1, 4);
        } else {
            fn_800E348C(entity, 8, 0, 1, 4);
        }
        entity->state92++;
        /* fall through */
    case 1:
        fn_800E36CC(entity);
        break;
    }
}
