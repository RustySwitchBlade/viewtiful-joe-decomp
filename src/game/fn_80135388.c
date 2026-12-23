#include "game_entity.h"

extern void (*lbl_8023D668[])(GameEntity*);

void fn_80135388(GameEntity* entity) {
    lbl_8023D668[entity->kind90](entity);
}
