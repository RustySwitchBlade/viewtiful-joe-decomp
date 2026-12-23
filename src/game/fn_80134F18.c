#include "game_entity.h"

extern void (*lbl_8023D660[])(GameEntity*);

void fn_80134F18(GameEntity* entity) {
    lbl_8023D660[entity->kind90](entity);
}
