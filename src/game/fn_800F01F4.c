#include "game_entity.h"

extern void (*lbl_802256A8[])(GameEntity*);

void fn_800F01F4(GameEntity* entity) {
    lbl_802256A8[entity->kind90](entity);
}
