#include "game_entity.h"

extern void (*lbl_80218B10[])(GameEntity*);

void fn_8006AAE8(GameEntity* entity) {
    lbl_80218B10[entity->state91](entity);
}
