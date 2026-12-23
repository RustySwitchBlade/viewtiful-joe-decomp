#include "game_entity.h"

void fn_8019CAC0(GameEntity* entity);

void fn_80036B58(GameEntity* entity) {
    GameEntity** link = entity->links8B4;
    u32 i;

    for (i = 0; i < 32; i++, link++) {
        if (*link != NULL) {
            if ((u16)((*link)->type222 - 0x11E) <= 1) {
                fn_8019CAC0(*link);
            }
            *link = NULL;
        }
    }
}
