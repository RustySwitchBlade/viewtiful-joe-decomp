#include "game_entity.h"

extern void (*lbl_8021CFB8[])(GameEntity*);

void fn_8009ECA8(GameEntity* entity) {
    lbl_8021CFB8[entity->state91](entity);
}
