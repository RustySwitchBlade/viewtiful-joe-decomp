#include "game_entity.h"

extern void (*lbl_8023C11C[])(GameEntity*);

void fn_8012C410(GameEntity* entity) {
    lbl_8023C11C[entity->kind90](entity);
}
