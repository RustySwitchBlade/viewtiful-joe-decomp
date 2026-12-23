#include "game_entity.h"

extern void (*lbl_802179BC[])(GameEntity*);

void fn_80057990(GameEntity* entity) {
    lbl_802179BC[entity->state91](entity);
}
