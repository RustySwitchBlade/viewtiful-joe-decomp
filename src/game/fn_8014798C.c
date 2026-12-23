#include "game_entity.h"

extern void (*lbl_8023E7AC[])(GameEntity*);

void fn_8014798C(GameEntity* entity) {
    lbl_8023E7AC[entity->kind90](entity);
}
