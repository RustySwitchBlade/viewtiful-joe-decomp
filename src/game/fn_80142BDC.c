#include "game_entity.h"

extern void (*lbl_8023E708[])(GameEntity*);

void fn_80142BDC(GameEntity* entity) {
    lbl_8023E708[entity->kind90](entity);
}
