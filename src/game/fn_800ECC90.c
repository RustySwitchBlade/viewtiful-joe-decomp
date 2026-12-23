#include "game_entity.h"

extern void (*lbl_80225598[])(GameEntity*);

void fn_800ECC90(GameEntity* entity) {
    lbl_80225598[entity->kind90](entity);
}
