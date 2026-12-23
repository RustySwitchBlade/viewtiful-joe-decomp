#include "game_entity.h"

extern void (*lbl_8021719C[])(GameEntity*);

void fn_80050B94(GameEntity* entity) {
    lbl_8021719C[entity->state91](entity);
}
