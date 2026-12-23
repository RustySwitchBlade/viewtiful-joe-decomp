#include "game_entity.h"

extern void (*lbl_8023C068[])(GameEntity*);

void fn_8012ACB8(GameEntity* entity) {
    lbl_8023C068[entity->kind90](entity);
}
