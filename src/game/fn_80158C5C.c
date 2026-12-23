#include "game_entity.h"

extern void (*lbl_802437AC[])(GameEntity*);

void fn_80158C5C(GameEntity* entity) {
    lbl_802437AC[entity->kind90](entity);
}
