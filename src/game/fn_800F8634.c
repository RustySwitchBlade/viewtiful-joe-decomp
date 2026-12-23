#include "game_entity.h"

extern void (*lbl_802262F0[])(GameEntity*);

void fn_800F8634(GameEntity* entity) {
    lbl_802262F0[entity->kind90](entity);
}
