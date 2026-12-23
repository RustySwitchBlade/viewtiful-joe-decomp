#include "game_entity.h"

extern void (*lbl_8023FCEC[])(GameEntity*);

void fn_8014AE24(GameEntity* entity) {
    lbl_8023FCEC[entity->kind90](entity);
}
