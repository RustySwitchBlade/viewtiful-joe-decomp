#include "game_entity.h"

extern void (*lbl_8021E274[])(GameEntity*);

void fn_800AC838(GameEntity* entity) {
    lbl_8021E274[entity->state91](entity);
}
