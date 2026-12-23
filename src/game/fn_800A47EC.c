#include "game_entity.h"

extern void (*lbl_8021D7E8[])(GameEntity*);

void fn_800A47EC(GameEntity* entity) {
    lbl_8021D7E8[entity->state91](entity);
}
