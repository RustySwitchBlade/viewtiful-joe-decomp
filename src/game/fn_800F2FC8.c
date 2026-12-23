#include "game_entity.h"

extern void (*lbl_80225B80[])(GameEntity*);

void fn_800F2FC8(GameEntity* entity) {
    lbl_80225B80[entity->state91](entity);
}
