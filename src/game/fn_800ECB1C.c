#include "game_entity.h"

extern void (*lbl_80225590[])(GameEntity*);

void fn_800ECB1C(GameEntity* entity) {
    lbl_80225590[entity->kind90](entity);
}
