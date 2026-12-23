#include "game_entity.h"

extern void (*lbl_8023C060[])(GameEntity*);

void fn_8012A98C(GameEntity* entity) {
    lbl_8023C060[entity->kind90](entity);
}
