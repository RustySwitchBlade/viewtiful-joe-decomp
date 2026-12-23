#include "game_entity.h"

extern void (*lbl_8021AF98[])(GameEntity*);

void fn_800838FC(GameEntity* entity) {
    lbl_8021AF98[entity->state91](entity);
}
