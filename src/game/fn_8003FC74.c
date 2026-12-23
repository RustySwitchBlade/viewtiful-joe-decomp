#include "game_entity.h"

void fn_800E36CC(void* object);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);

void fn_8003FC74(GameEntity* entity) {
    fn_800E36CC(entity);
    fn_800E9668(&entity->transform, &entity->offset268);
}
