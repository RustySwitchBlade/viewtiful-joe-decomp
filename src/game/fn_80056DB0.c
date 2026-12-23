#include "game_entity.h"

extern void (*lbl_802178DC[])(GameEntity*);

void fn_80056DB0(GameEntity* entity) {
    lbl_802178DC[entity->state91](entity);
}
