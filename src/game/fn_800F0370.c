#include "game_entity.h"

extern void (*lbl_802256C4[])(GameEntity*);

void fn_800F0370(GameEntity* entity) {
    lbl_802256C4[entity->kind90](entity);
}
