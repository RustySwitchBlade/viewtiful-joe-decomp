#include "game_entity.h"

f32 fn_80032CF8(GameEntity* entity);

int fn_80032F30(GameEntity* entity) {
    if (fn_80032CF8(entity) > 0.0f) {
        if (entity->transform.rotation.y < 1.5707964f && entity->transform.rotation.y > -1.5707964f) {
            return 1;
        }
    } else {
        if (entity->transform.rotation.y > 1.5707964f || entity->transform.rotation.y < -1.5707964f) {
            return 1;
        }
    }
    return 0;
}
