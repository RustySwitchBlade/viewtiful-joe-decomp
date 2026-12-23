#include "game_entity.h"

extern void (*lbl_80241D00[])(GameEntity*);

void fn_8015536C(GameEntity* entity) {
    lbl_80241D00[entity->kind90](entity);
}
