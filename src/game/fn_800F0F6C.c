#include "game_entity.h"

extern void (*lbl_802257B4[])(GameEntity*);

void fn_800F0F6C(GameEntity* entity) {
    lbl_802257B4[entity->kind90](entity);
}
