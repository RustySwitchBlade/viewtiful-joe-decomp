#include "game_entity.h"

extern void (*lbl_8021D9D0[])(GameEntity*);

void fn_800A5F20(GameEntity* entity) {
    lbl_8021D9D0[entity->state91](entity);
}
