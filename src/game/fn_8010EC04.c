#include "game_entity.h"

extern void (*lbl_80226A4C[])(GameEntity*);

void fn_8010EC04(GameEntity* entity) {
    lbl_80226A4C[entity->state91](entity);
}
