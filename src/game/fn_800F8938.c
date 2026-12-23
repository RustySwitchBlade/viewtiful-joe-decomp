#include "game_entity.h"

extern void (*lbl_80226314[])(GameEntity*);

void fn_800F8938(GameEntity* entity) {
    lbl_80226314[entity->kind90](entity);
}
