#include "game_entity.h"

extern void (*lbl_802262E4[])(GameEntity*);

void fn_800F8390(GameEntity* entity) {
    lbl_802262E4[entity->kind90](entity);
}
