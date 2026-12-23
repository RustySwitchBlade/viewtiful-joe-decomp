#include "game_entity.h"

extern void (*lbl_8022566C[])(GameEntity*);

void fn_800EF488(GameEntity* entity) {
    lbl_8022566C[entity->kind90](entity);
}
