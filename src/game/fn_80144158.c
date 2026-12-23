#include "game_entity.h"

extern void (*lbl_8023E768[])(GameEntity*);

void fn_80144158(GameEntity* entity) {
    lbl_8023E768[entity->kind90](entity);
}
