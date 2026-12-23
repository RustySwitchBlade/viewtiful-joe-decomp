#include "game_entity.h"

extern void (*lbl_8021E164[])(GameEntity*);

void fn_800AAB48(GameEntity* entity) {
    lbl_8021E164[entity->state91](entity);
}
