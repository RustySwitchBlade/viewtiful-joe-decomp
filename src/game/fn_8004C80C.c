#include "game_entity.h"

int fn_8004C80C(GameEntity* entity) {
    if (entity->valueB1C < entity->referenceY) {
        return 0;
    }
    return 1;
}
