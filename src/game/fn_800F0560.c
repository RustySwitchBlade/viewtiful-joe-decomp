#include "game_entity.h"

extern void (*lbl_802256F4[])(GameEntity*);

void fn_800F0560(GameEntity* entity) {
    lbl_802256F4[entity->kind90](entity);
}
