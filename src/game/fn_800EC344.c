#include "game_entity.h"

extern void (*lbl_80225530[])(GameEntity*);

void fn_800EC344(GameEntity* entity) {
    lbl_80225530[entity->kind90](entity);
}
