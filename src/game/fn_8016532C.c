#include "game_entity.h"

extern void (*lbl_80244C58[])(GameEntity*);

void fn_8016532C(GameEntity* entity) {
    lbl_80244C58[entity->kind90](entity);
}
