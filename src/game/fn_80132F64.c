#include "game_entity.h"

extern void (*lbl_8023D634[])(GameEntity*);

void fn_80132F64(GameEntity* entity) {
    lbl_8023D634[entity->kind90](entity);
}
