#include "game_entity.h"

f32 fn_80033188(const GameVec3* a, const GameVec3* b);

f32 fn_80032CF8(GameEntity* entity) {
    return fn_80033188(&entity->transform.position, &lbl_802C6280.transform.position);
}
