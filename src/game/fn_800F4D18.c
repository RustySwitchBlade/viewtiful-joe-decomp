#include "game_entity.h"

extern void (*lbl_802260B0[])(GameEntity*);

void fn_800F4D18(GameEntity* entity) {
    lbl_802260B0[entity->kind90](entity);
}
