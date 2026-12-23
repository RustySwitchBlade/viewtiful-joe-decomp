#include "game_entity.h"

extern void (*lbl_8023D63C[])(GameEntity*);

void fn_8013328C(GameEntity* entity) {
    lbl_8023D63C[entity->kind90](entity);
}
