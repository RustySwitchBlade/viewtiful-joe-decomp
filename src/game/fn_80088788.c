#include "game_entity.h"

extern void (*lbl_8021B9EC[])(GameEntity*);

void fn_80088788(GameEntity* entity) {
    lbl_8021B9EC[entity->state91](entity);
}
