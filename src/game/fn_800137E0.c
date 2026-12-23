#include "game_entity.h"

int fn_800137E0(GameEntity* entity) {
    if (entity->valueB1C < entity->referenceY) {
        return 0;
    }
    return 1;
}
