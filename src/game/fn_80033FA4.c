#include "game_entity.h"

int fn_800A214C(GameEntity* entity, int value);
void fn_80036EB8(GameEntity* entity);
extern void (*lbl_802168C0[])(GameEntity* entity);

void fn_80033FA4(GameEntity* entity) {
    if (fn_800A214C(entity, 20) == 0) {
        fn_80036EB8(entity);
    }
    lbl_802168C0[entity->state91](entity);
}
