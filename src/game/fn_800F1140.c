#include "game_entity.h"

extern void (*lbl_802257C0[])(GameEntity*);

void fn_800F1140(GameEntity* entity) {
    lbl_802257C0[entity->kind90](entity);
}
