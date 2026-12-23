#include "game_entity.h"

extern void (*lbl_80225704[])(GameEntity*);

void fn_800F0984(GameEntity* entity) {
    lbl_80225704[entity->kind90](entity);
}
