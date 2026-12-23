#include "game_entity.h"

extern void (*lbl_8024A5A8[])(GameEntity*);

void fn_80195CAC(GameEntity* entity) {
    lbl_8024A5A8[entity->kind90](entity);
}
