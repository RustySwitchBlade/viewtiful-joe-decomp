#include "game_entity.h"

extern void (*lbl_8021C960[])(GameEntity*);

void fn_8009A500(GameEntity* entity) {
    lbl_8021C960[entity->state91](entity);
}
