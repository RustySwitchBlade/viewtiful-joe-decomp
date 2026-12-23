#include "game_entity.h"

extern void (*lbl_802437B8[])(GameEntity*);

void fn_80159040(GameEntity* entity) {
    lbl_802437B8[entity->kind90](entity);
}
