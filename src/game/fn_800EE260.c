#include "game_entity.h"

extern void (*lbl_802255D0[])(GameEntity*);

void fn_800EE260(GameEntity* entity) {
    lbl_802255D0[entity->kind90](entity);
}
