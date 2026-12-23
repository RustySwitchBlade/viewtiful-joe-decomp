#include "game_entity.h"

extern void (*lbl_8022567C[])(GameEntity*);

void fn_800EF540(GameEntity* entity) {
    lbl_8022567C[entity->kind90](entity);
}
