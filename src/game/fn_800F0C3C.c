#include "game_entity.h"

extern void (*lbl_80225794[])(GameEntity*);

void fn_800F0C3C(GameEntity* entity) {
    lbl_80225794[entity->kind90](entity);
}
