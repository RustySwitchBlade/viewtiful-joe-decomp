#include "game_entity.h"

extern void (*lbl_80218044[])(GameEntity*);

void fn_80061020(GameEntity* entity) {
    lbl_80218044[entity->state91](entity);
}
