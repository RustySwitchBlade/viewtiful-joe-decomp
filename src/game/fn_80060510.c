#include "game_entity.h"

extern void (*lbl_8021802C[])(GameEntity*);

void fn_80060510(GameEntity* entity) {
    lbl_8021802C[entity->state91](entity);
}
