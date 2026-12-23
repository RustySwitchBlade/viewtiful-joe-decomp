#include "game_entity.h"

f32 fn_80032D24(GameVec3 position);

f32 fn_80032DE0(GameEntity* entity) {
    return fn_80032D24(entity->transform.position);
}
