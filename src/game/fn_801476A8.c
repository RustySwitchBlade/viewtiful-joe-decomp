#include "game_entity.h"

extern void (*lbl_8023E7A4[])(GameEntity*);

void fn_801476A8(GameEntity* entity) {
    lbl_8023E7A4[entity->kind90](entity);
}
