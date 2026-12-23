#include "game_entity.h"

GameEntity* fn_800E9938(s32 id, int selector) {
    GameEntity* entities[256];
    int count = fn_800EA708(entities, 0x2003, 0x80);
    s16 i;
    GameEntity* entity;
    for (i = 0; i < count; i++) {
        entity = entities[i];
        if ((selector == 0 && entity->id30C == id) ||
            (selector == 1 && entity->id314 == id)) {
            return entity;
        }
    }
    return 0;
}
