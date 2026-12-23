#include "game_entity.h"

extern void (*lbl_80225BDC[])(GameEntity*);

void fn_800F3BAC(GameEntity* entity) {
    lbl_80225BDC[entity->kind90](entity);
}
