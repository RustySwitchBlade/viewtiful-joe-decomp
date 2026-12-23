#include "game_entity.h"

extern void (*lbl_80225A7C[])(GameEntity*);

void fn_800F2604(GameEntity* entity) {
    lbl_80225A7C[entity->kind90](entity);
}
