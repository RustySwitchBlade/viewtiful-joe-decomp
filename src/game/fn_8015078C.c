#include "game_entity.h"

extern void (*lbl_80240C58[])(GameEntity*);

void fn_8015078C(GameEntity* entity) {
    lbl_80240C58[entity->kind90](entity);
}
