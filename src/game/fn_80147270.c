#include "game_entity.h"

extern void (*lbl_8023E79C[])(GameEntity*);

void fn_80147270(GameEntity* entity) {
    lbl_8023E79C[entity->kind90](entity);
}
