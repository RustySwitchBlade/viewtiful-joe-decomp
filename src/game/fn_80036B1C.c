#include "game_entity.h"

void fn_80036B58(GameEntity* entity);

void fn_80036B1C(GameEntity* entity) {
    register int zero asm("r0");
    fn_80036B58(entity);
    zero = 0;
    entity->value1050 = zero;
    entity->state830 = zero;
    entity->state1041 = zero;
}
