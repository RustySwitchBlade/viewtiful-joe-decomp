#include "game_entity.h"

extern void (*lbl_80225A2C[])(GameEntity*);

void fn_800F1C38(GameEntity* entity) {
    lbl_80225A2C[entity->kind90](entity);
}
