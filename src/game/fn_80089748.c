#include "game_entity.h"

extern void (*lbl_8021BB68[])(GameEntity*);

void fn_80089748(GameEntity* entity) {
    lbl_8021BB68[entity->state91](entity);
}
