#include "game_entity.h"

extern void (*lbl_80244C4C[])(GameEntity*);

void fn_801642E8(GameEntity* entity) {
    lbl_80244C4C[entity->kind90](entity);
}
