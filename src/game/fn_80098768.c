#include "game_entity.h"

extern void (*lbl_8021C7F0[])(GameEntity*);

void fn_80098768(GameEntity* entity) {
    lbl_8021C7F0[entity->state91](entity);
}
