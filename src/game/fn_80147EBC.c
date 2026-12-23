#include "game_entity.h"

extern void (*lbl_8023E8A8[])(GameEntity*);

void fn_80147EBC(GameEntity* entity) {
    lbl_8023E8A8[entity->kind90](entity);
}
