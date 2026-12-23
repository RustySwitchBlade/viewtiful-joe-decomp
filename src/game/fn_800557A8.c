#include "game_entity.h"

extern void (*lbl_80217778[])(GameEntity*);

void fn_800557A8(GameEntity* entity) {
    lbl_80217778[entity->state91](entity);
}
