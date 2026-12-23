#include "game_entity.h"

extern void (*lbl_802158D0[])(GameEntity* entity);

void fn_80030FC8(GameEntity* entity) {
    lbl_802158D0[entity->state91](entity);
}
