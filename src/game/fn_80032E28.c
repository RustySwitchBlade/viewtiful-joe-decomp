#include "game_entity.h"

f32 fn_80032CF8(GameEntity* entity);

f32 fn_80032E28(GameEntity* entity) {
    return fn_80032CF8(entity) < 0.0f ? 3.1415927f : 0.0f;
}
