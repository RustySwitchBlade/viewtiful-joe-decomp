#include "game_entity.h"

GameEntity* fn_800E99CC(s32 id, GameEntity* entity, int selector) {
    if ((selector == 0 && entity->id30C == id) ||
        (selector == 1 && entity->id314 == id)) {
        return entity;
    }
    return 0;
}
