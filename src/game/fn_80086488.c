#include "game_entity.h"

extern void (*lbl_8021B6E0[])(GameEntity*);

void fn_80086488(GameEntity* entity) {
    lbl_8021B6E0[entity->state91](entity);
}
