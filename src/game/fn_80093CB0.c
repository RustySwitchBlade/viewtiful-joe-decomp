#include "game_entity.h"

extern void (*lbl_8021C2EC[])(GameEntity*);

void fn_80093CB0(GameEntity* entity) {
    lbl_8021C2EC[entity->state91](entity);
}
