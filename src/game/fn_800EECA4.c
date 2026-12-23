#include "game_entity.h"

extern void (*lbl_80225610[])(GameEntity*);

void fn_800EECA4(GameEntity* entity) {
    lbl_80225610[entity->state91](entity);
}
