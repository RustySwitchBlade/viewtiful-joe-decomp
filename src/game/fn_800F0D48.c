#include "game_entity.h"

extern void (*lbl_802257A4[])(GameEntity*);

void fn_800F0D48(GameEntity* entity) {
    lbl_802257A4[entity->kind90](entity);
}
