#include "game_entity.h"

extern void (*lbl_80227620[])(GameEntity*);

void fn_801100B8(GameEntity* entity) {
    lbl_80227620[entity->kind90](entity);
}
