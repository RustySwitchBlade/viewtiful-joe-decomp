#include "game_entity.h"

extern void (*lbl_8023D62C[])(GameEntity*);

void fn_80132EE8(GameEntity* entity) {
    lbl_8023D62C[entity->kind90](entity);
}
