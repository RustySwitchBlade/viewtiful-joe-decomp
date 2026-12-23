#include "game_entity.h"

extern void (*lbl_8022564C[])(GameEntity*);

void fn_800EF1F4(GameEntity* entity) {
    lbl_8022564C[entity->kind90](entity);
}
