#include "game_entity.h"

int fn_800A214C(GameEntity* entity, int value);
void fn_8004B370(GameEntity* entity);
extern void (*lbl_80216CE4[])(GameEntity* entity);

void fn_80046050(GameEntity* entity) {
    if (fn_800A214C(entity, 20) == 0) {
        fn_8004B370(entity);
    }
    lbl_80216CE4[entity->state91](entity);
}
