#include "game_entity.h"

extern void (*lbl_8023C124[])(GameEntity*);

void fn_8012C8A0(GameEntity* entity) {
    lbl_8023C124[entity->kind90](entity);
}
