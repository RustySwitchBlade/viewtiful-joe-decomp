#include "game_entity.h"

extern void (*lbl_8022550C[])(GameEntity*);

void fn_800EBDF0(GameEntity* entity) {
    lbl_8022550C[entity->kind90](entity);
}
