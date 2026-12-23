#include "game_entity.h"

extern void (*lbl_80225B74[])(GameEntity*);

void fn_800F2F68(GameEntity* entity) {
    lbl_80225B74[entity->kind90](entity);
}
