#include "game_entity.h"

extern void (*lbl_802256D4[])(GameEntity*);

void fn_800F0404(GameEntity* entity) {
    lbl_802256D4[entity->kind90](entity);
}
