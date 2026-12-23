#include "game_entity.h"

extern void (*lbl_8023E540[])(GameEntity*);

void fn_8013B9D0(GameEntity* entity) {
    lbl_8023E540[entity->state91](entity);
}
