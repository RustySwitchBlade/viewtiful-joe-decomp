#include "game_entity.h"

extern void (*lbl_8021DB58[])(GameEntity*);

void fn_800A6A80(GameEntity* entity) {
    lbl_8021DB58[entity->state91](entity);
}
