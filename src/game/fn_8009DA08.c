#include "game_entity.h"

extern void (*lbl_8021CEB0[])(GameEntity*);

void fn_8009DA08(GameEntity* entity) {
    lbl_8021CEB0[entity->state91](entity);
}
