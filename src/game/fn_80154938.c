#include "game_entity.h"

extern void (*lbl_80241CF4[])(GameEntity*);

void fn_80154938(GameEntity* entity) {
    lbl_80241CF4[entity->kind90](entity);
}
