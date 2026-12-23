#include "game_entity.h"

extern void (*lbl_8021A114[])(GameEntity*);

void fn_8007595C(GameEntity* entity) {
    lbl_8021A114[entity->state91](entity);
}
