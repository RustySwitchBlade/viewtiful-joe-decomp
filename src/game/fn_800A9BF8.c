#include "game_entity.h"

extern void (*lbl_8021DEE4[])(GameEntity*);

void fn_800A9BF8(GameEntity* entity) {
    lbl_8021DEE4[entity->state91](entity);
}
