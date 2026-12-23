#include "game_entity.h"

extern void (*lbl_8021F13C[])(GameEntity*);

void fn_800BD1C0(GameEntity* entity) {
    lbl_8021F13C[entity->state91](entity);
}
