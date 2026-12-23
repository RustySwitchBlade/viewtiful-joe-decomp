#include "game_entity.h"

extern void (*lbl_8023E770[])(GameEntity*);

void fn_80144494(GameEntity* entity) {
    lbl_8023E770[entity->kind90](entity);
}
