#include "game_entity.h"

extern void (*lbl_8023D680[])(GameEntity*);

void fn_8013804C(GameEntity* entity) {
    lbl_8023D680[entity->kind90](entity);
}
