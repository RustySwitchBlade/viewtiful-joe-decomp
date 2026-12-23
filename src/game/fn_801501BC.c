#include "game_entity.h"

extern void (*lbl_80240C4C[])(GameEntity*);

void fn_801501BC(GameEntity* entity) {
    lbl_80240C4C[entity->kind90](entity);
}
