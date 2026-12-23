#include "game_entity.h"

extern void (*lbl_80225714[])(GameEntity*);

void fn_800F0AE8(GameEntity* entity) {
    lbl_80225714[entity->kind90](entity);
}
