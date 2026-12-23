#include "game_entity.h"

extern void (*lbl_8023FAF8[])(GameEntity*);

void fn_80149EA4(GameEntity* entity) {
    lbl_8023FAF8[entity->kind90](entity);
}
