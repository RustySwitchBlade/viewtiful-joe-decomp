#include "game_entity.h"

extern void (*lbl_8021DE58[])(GameEntity*);

void fn_800A80AC(GameEntity* entity) {
    lbl_8021DE58[entity->state91](entity);
}
