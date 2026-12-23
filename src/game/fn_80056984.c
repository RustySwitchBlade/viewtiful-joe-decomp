#include "game_entity.h"

extern void (*lbl_802178D4[])(GameEntity*);

void fn_80056984(GameEntity* entity) {
    lbl_802178D4[entity->state91](entity);
}
