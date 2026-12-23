#include "game_entity.h"

extern void (*lbl_80240C64[])(GameEntity*);

void fn_8015153C(GameEntity* entity) {
    lbl_80240C64[entity->kind90](entity);
}
