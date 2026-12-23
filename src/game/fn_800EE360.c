#include "game_entity.h"

extern void (*lbl_802255F0[])(GameEntity*);

void fn_800EE360(GameEntity* entity) {
    lbl_802255F0[entity->kind90](entity);
}
