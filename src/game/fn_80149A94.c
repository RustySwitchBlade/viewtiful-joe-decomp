#include "game_entity.h"

extern void (*lbl_8023FA48[])(GameEntity*);

void fn_80149A94(GameEntity* entity) {
    lbl_8023FA48[entity->kind90](entity);
}
