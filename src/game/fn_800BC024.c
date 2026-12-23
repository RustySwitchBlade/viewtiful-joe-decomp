#include "game_entity.h"

extern void (*lbl_8021F010[])(GameEntity*);

void fn_800BC024(GameEntity* entity) {
    lbl_8021F010[entity->state91](entity);
}
