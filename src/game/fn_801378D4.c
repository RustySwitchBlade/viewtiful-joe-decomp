#include "game_entity.h"

extern void (*lbl_8023D678[])(GameEntity*);

void fn_801378D4(GameEntity* entity) {
    lbl_8023D678[entity->kind90](entity);
}
