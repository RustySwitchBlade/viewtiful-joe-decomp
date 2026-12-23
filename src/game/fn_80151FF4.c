#include "game_entity.h"

extern void (*lbl_80240C78[])(GameEntity*);

void fn_80151FF4(GameEntity* entity) {
    lbl_80240C78[entity->kind90](entity);
}
