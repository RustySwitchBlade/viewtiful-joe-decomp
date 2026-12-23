#include "game_entity.h"

extern void (*lbl_8023FAE8[])(GameEntity*);

void fn_80149B10(GameEntity* entity) {
    lbl_8023FAE8[entity->kind90](entity);
}
