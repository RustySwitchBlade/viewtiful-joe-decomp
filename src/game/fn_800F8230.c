#include "game_entity.h"

extern void (*lbl_802262D4[])(GameEntity*);

void fn_800F8230(GameEntity* entity) {
    lbl_802262D4[entity->kind90](entity);
}
