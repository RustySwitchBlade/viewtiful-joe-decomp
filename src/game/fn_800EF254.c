#include "game_entity.h"

extern void (*lbl_8022565C[])(GameEntity*);

void fn_800EF254(GameEntity* entity) {
    lbl_8022565C[entity->kind90](entity);
}
