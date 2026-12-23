#include "game_entity.h"

extern void (*lbl_80217ACC[])(GameEntity*);

void fn_80058C04(GameEntity* entity) {
    lbl_80217ACC[entity->state91](entity);
}
