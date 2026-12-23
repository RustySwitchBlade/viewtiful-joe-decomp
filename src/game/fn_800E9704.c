#include "game_entity.h"

int fn_800E9704(s32 id, const GameEntity* entity) {
    int result = 0;
    if (entity->id30C == id) {
        result = entity->transform.position.y == entity->referenceY;
    }
    return result;
}
