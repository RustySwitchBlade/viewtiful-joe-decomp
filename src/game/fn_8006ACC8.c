#include "game_entity.h"

extern void (*lbl_80218B1C[])(GameEntity*);

void fn_8006ACC8(GameEntity* entity) {
    lbl_80218B1C[entity->state91](entity);
}
