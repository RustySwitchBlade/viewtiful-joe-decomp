#include "game_entity.h"

extern void (*lbl_80225A3C[])(GameEntity*);

void fn_800F1D38(GameEntity* entity) {
    lbl_80225A3C[entity->kind90](entity);
}
