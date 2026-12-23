#include "game_entity.h"

extern void (*lbl_8023E8B8[])(GameEntity*);

void fn_80148C94(GameEntity* entity) {
    lbl_8023E8B8[entity->kind90](entity);
}
