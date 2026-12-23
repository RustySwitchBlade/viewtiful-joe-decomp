#include "game_entity.h"

extern void (*lbl_80240AB4[])(GameEntity*);

void fn_8014E73C(GameEntity* entity) {
    lbl_80240AB4[entity->kind90](entity);
}
