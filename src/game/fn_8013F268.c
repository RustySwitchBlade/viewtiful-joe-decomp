#include "game_entity.h"

extern void (*lbl_8023E6D8[])(GameEntity*);

void fn_8013F268(GameEntity* entity) {
    lbl_8023E6D8[entity->kind90](entity);
}
