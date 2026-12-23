#include "game_entity.h"

extern void (*lbl_80217E9C[])(GameEntity*);

void fn_8005DBC0(GameEntity* entity) {
    lbl_80217E9C[entity->state91](entity);
}
