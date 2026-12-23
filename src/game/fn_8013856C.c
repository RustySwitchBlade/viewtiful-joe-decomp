#include "game_entity.h"

extern void (*lbl_8023E524[])(GameEntity*);

void fn_8013856C(GameEntity* entity) {
    lbl_8023E524[entity->kind90](entity);
}
