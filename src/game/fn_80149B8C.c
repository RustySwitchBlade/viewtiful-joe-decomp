#include "game_entity.h"

extern void (*lbl_8023FAF0[])(GameEntity*);

void fn_80149B8C(GameEntity* entity) {
    lbl_8023FAF0[entity->kind90](entity);
}
