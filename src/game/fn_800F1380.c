#include "game_entity.h"

extern void (*lbl_802257E0[])(GameEntity*);

void fn_800F1380(GameEntity* entity) {
    lbl_802257E0[entity->kind90](entity);
}
