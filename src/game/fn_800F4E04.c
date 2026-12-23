#include "game_entity.h"

extern void (*lbl_802260C0[])(GameEntity*);

void fn_800F4E04(GameEntity* entity) {
    lbl_802260C0[entity->kind90](entity);
}
