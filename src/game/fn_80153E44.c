#include "game_entity.h"

extern void (*lbl_80241CEC[])(GameEntity*);

void fn_80153E44(GameEntity* entity) {
    lbl_80241CEC[entity->kind90](entity);
}
