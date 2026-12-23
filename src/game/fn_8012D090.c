#include "game_entity.h"

extern void (*lbl_8023C12C[])(GameEntity*);

void fn_8012D090(GameEntity* entity) {
    lbl_8023C12C[entity->kind90](entity);
}
