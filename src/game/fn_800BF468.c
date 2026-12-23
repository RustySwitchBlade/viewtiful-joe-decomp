#include "game_entity.h"

extern void (*lbl_8021F280[])(GameEntity*);

void fn_800BF468(GameEntity* entity) {
    lbl_8021F280[entity->state91](entity);
}
