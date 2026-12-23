#include "game_entity.h"

extern void (*lbl_80243470[])(GameEntity*);

void fn_80158A94(GameEntity* entity) {
    lbl_80243470[entity->kind90](entity);
}
