#include "game_entity.h"

extern void (*lbl_802257D0[])(GameEntity*);

void fn_800F1224(GameEntity* entity) {
    lbl_802257D0[entity->kind90](entity);
}
