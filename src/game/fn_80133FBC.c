#include "game_entity.h"

extern void (*lbl_8023D644[])(GameEntity*);

void fn_80133FBC(GameEntity* entity) {
    lbl_8023D644[entity->kind90](entity);
}
