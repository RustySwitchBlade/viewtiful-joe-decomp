#include "game_entity.h"

extern void (*lbl_8021B09C[])(GameEntity*);

void fn_80083DC8(GameEntity* entity) {
    lbl_8021B09C[entity->state91](entity);
}
