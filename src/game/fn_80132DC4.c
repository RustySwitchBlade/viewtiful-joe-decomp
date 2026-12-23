#include "game_entity.h"

extern void (*lbl_8023D5B8[])(GameEntity*);

void fn_80132DC4(GameEntity* entity) {
    lbl_8023D5B8[entity->kind90](entity);
}
