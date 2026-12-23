#include "game_entity.h"

extern void (*lbl_8023E77C[])(GameEntity*);

void fn_80144828(GameEntity* entity) {
    lbl_8023E77C[entity->kind90](entity);
}
