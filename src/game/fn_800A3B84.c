#include "game_entity.h"

int fn_800C3358(GameEntity* entity, int type);
void fn_8019CAC0(GameEntity* entity);

void fn_800A3B84(GameEntity* entity) {
    GameEntity** link = entity->links8B4;
    u32 i;

    for (i = 0; i < 32; i++, link++) {
        if (*link != NULL) {
            if (fn_800C3358(*link, 0x122)) {
                fn_8019CAC0(*link);
            }
            *link = NULL;
        }
    }
}
