#include "game_entity.h"

extern void (*lbl_80225524[])(GameEntity*);

void fn_800EC1CC(GameEntity* entity) {
    lbl_80225524[entity->kind90](entity);
}
