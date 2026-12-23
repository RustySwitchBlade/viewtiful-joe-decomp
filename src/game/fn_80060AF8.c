#include "game_entity.h"

extern void (*lbl_8021803C[])(GameEntity*);

void fn_80060AF8(GameEntity* entity) {
    lbl_8021803C[entity->state92](entity);
}
