#include "game_entity.h"

extern void (*lbl_802260F0[])(GameEntity*);

void fn_800F6618(GameEntity* entity) {
    lbl_802260F0[entity->state91](entity);
}
