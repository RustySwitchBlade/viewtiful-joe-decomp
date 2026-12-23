#include "game_entity.h"

extern void (*lbl_80221244[])(GameEntity*);

void fn_800D5664(GameEntity* entity) {
    lbl_80221244[entity->kind90](entity);
}
