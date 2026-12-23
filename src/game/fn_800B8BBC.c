#include "game_entity.h"

extern void (*lbl_8021EB10[])(GameEntity*);

void fn_800B8BBC(GameEntity* entity) {
    lbl_8021EB10[entity->kind90](entity);
}
