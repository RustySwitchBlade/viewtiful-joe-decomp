#include "game_entity.h"

extern void (*lbl_802437A4[])(GameEntity*);

void fn_80158BE0(GameEntity* entity) {
    lbl_802437A4[entity->kind90](entity);
}
