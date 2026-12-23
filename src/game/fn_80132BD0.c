#include "game_entity.h"

extern void (*lbl_8023C180[])(GameEntity*);

void fn_80132BD0(GameEntity* entity) {
    lbl_8023C180[entity->kind90](entity);
}
