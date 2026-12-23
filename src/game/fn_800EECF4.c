#include "game_entity.h"

extern void (*lbl_8022561C[])(GameEntity*);

void fn_800EECF4(GameEntity* entity) {
    lbl_8022561C[entity->kind90](entity);
}
