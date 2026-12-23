#include "game_entity.h"

extern void (*lbl_8021F038[])(GameEntity*);

void fn_800BC2CC(GameEntity* entity) {
    lbl_8021F038[entity->state91](entity);
}
