#include "game_entity.h"
#include "game_math.h"

void fn_80036B1C(GameEntity* entity);
void fn_800E36CC(void* object);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);

void fn_80035598(GameEntity* entity) {
    fn_80036B1C(entity);
    fn_800E36CC(entity);
    fn_800E9668(&entity->transform, &entity->offset268);
}
