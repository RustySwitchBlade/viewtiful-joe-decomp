#include "game_entity.h"

void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800E36CC(void* object);

void fn_80023108(GameEntity* entity) {
    fn_800FE8D8(entity, 4, 0, 6, 0);
    fn_800E36CC(entity);
}
