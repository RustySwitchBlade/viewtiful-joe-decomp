#include "game_entity.h"

extern void (*lbl_8023B7EC[])(GameEntity*);

void fn_8011C8E8(GameEntity* entity) {
    lbl_8023B7EC[entity->kind90](entity);
}
