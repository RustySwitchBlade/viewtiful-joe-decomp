#include "game_entity.h"

extern void (*lbl_80225574[])(GameEntity*);

void fn_800EC6F4(GameEntity* entity) {
    lbl_80225574[entity->kind90](entity);
}
