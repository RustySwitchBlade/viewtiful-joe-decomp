#include "game_entity.h"

extern void (*lbl_80217EB8[])(GameEntity*);

void fn_8005FBE4(GameEntity* entity) {
    lbl_80217EB8[entity->state91](entity);
}
