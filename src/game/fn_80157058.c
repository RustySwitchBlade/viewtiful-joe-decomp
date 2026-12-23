#include "game_entity.h"

extern void (*lbl_80241D38[])(GameEntity*);

void fn_80157058(GameEntity* entity) {
    lbl_80241D38[entity->kind90](entity);
}
