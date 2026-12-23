#include "game_entity.h"

extern void (*lbl_8021717C[])(GameEntity*);

void fn_80050B5C(GameEntity* entity) {
    lbl_8021717C[entity->state91](entity);
}
