#include "game_entity.h"

extern void (*lbl_802255C8[])(GameEntity*);

void fn_800ED198(GameEntity* entity) {
    lbl_802255C8[entity->kind90](entity);
}
