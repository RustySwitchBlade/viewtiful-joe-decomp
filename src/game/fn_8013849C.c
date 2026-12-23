#include "game_entity.h"

extern void (*lbl_8023E508[])(GameEntity*);

void fn_8013849C(GameEntity* entity) {
    lbl_8023E508[entity->kind90](entity);
}
