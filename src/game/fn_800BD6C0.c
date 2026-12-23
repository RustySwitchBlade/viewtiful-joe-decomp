#include "game_entity.h"

extern void (*lbl_8021F204[])(GameEntity*);

void fn_800BD6C0(GameEntity* entity) {
    lbl_8021F204[entity->state91](entity);
}
