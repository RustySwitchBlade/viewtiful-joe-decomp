#include "game_entity.h"

extern void (*lbl_802438D4[])(GameEntity*);

void fn_8015C858(GameEntity* entity) {
    lbl_802438D4[entity->kind90](entity);
}
