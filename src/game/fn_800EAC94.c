#include "game_entity.h"

extern void (*lbl_80225494[])(GameEntity*);

void fn_800EAC94(GameEntity* entity) {
    lbl_80225494[entity->kind90](entity);
}
