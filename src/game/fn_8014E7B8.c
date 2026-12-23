#include "game_entity.h"

extern void (*lbl_80240B4C[])(GameEntity*);

void fn_8014E7B8(GameEntity* entity) {
    lbl_80240B4C[entity->kind90](entity);
}
