#include "game_entity.h"

extern void (*lbl_80217794[])(GameEntity*);

void fn_80055E54(GameEntity* entity) {
    lbl_80217794[entity->state91](entity);
}
