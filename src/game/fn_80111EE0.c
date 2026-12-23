#include "game_entity.h"

extern void (*lbl_80227640[])(GameEntity*);

void fn_80111EE0(GameEntity* entity) {
    lbl_80227640[entity->kind90](entity);
}
