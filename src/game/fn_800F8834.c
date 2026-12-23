#include "game_entity.h"

extern void (*lbl_802262F8[])(GameEntity*);

void fn_800F8834(GameEntity* entity) {
    lbl_802262F8[entity->kind90](entity);
}
