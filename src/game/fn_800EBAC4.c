#include "game_entity.h"

extern void (*lbl_802254F0[])(GameEntity*);

void fn_800EBAC4(GameEntity* entity) {
    lbl_802254F0[entity->kind90](entity);
}
