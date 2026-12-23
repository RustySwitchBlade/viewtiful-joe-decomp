#include "game_entity.h"

extern void (*lbl_8022568C[])(GameEntity*);

void fn_800EFB98(GameEntity* entity) {
    lbl_8022568C[entity->kind90](entity);
}
