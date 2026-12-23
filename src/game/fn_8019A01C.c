#include "game_entity.h"

extern void (*lbl_8024A5C0[])(GameEntity*);

void fn_8019A01C(GameEntity* entity) {
    lbl_8024A5C0[entity->kind90](entity);
}
