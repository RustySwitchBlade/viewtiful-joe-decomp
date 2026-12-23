#include "game_entity.h"

extern void (*lbl_8023E714[])(GameEntity*);

void fn_801430B4(GameEntity* entity) {
    lbl_8023E714[entity->kind90](entity);
}
