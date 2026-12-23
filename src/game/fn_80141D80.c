#include "game_entity.h"

extern void (*lbl_8023E6F4[])(GameEntity*);

void fn_80141D80(GameEntity* entity) {
    lbl_8023E6F4[entity->kind90](entity);
}
