#include "game_entity.h"

extern void (*lbl_8023FCE0[])(GameEntity*);

void fn_8014A620(GameEntity* entity) {
    lbl_8023FCE0[entity->kind90](entity);
}
