#include "game_entity.h"

extern void (*lbl_802255E0[])(GameEntity*);

void fn_800EE2CC(GameEntity* entity) {
    lbl_802255E0[entity->kind90](entity);
}
