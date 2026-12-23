#include "game_entity.h"

extern void (*lbl_80225A88[])(GameEntity*);

void fn_800F26B8(GameEntity* entity) {
    lbl_80225A88[entity->state91](entity);
}
