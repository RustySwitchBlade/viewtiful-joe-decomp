#include "game_entity.h"

extern void (*lbl_8022610C[])(GameEntity*);

void fn_800F6C50(GameEntity* entity) {
    lbl_8022610C[entity->kind90](entity);
}
