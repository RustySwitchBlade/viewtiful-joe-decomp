#include "game_entity.h"

extern void (*lbl_80218958[])(GameEntity*);

void fn_800696E8(GameEntity* entity) {
    lbl_80218958[entity->state91](entity);
}
