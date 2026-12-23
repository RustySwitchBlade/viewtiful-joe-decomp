#include "game_entity.h"

extern void (*lbl_8024A5B0[])(GameEntity*);

void fn_80197EB8(GameEntity* entity) {
    lbl_8024A5B0[entity->kind90](entity);
}
