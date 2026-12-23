#include "game_entity.h"

extern void (*lbl_80217758[])(GameEntity*);

void fn_800536E0(GameEntity* entity) {
    lbl_80217758[entity->state91](entity);
}
