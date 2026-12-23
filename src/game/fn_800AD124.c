#include "game_entity.h"

extern void (*lbl_8021E35C[])(GameEntity*);

void fn_800AD124(GameEntity* entity) {
    lbl_8021E35C[entity->kind90](entity);
}
