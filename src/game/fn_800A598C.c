#include "game_entity.h"

extern void (*lbl_8021D80C[])(GameEntity*);

void fn_800A598C(GameEntity* entity) {
    lbl_8021D80C[entity->state91](entity);
}
