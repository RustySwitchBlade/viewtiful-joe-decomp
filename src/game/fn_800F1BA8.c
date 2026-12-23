#include "game_entity.h"

extern void (*lbl_80225A1C[])(GameEntity*);

void fn_800F1BA8(GameEntity* entity) {
    lbl_80225A1C[entity->kind90](entity);
}
