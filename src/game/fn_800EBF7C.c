#include "game_entity.h"

extern void (*lbl_80225518[])(GameEntity*);

void fn_800EBF7C(GameEntity* entity) {
    lbl_80225518[entity->kind90](entity);
}
