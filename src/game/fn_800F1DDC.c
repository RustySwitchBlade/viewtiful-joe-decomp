#include "game_entity.h"

extern void (*lbl_80225A4C[])(GameEntity*);

void fn_800F1DDC(GameEntity* entity) {
    lbl_80225A4C[entity->kind90](entity);
}
