#include "game_entity.h"

extern void (*lbl_8021A5A4[])(GameEntity*);

void fn_80079F3C(GameEntity* entity) {
    lbl_8021A5A4[entity->state91](entity);
}
