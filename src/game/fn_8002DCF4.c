#include "game.h"
#include "game_entity.h"

/* Which of four z bands the entity is in, after wrapping z into [-200, period - 200] */
int fn_8002DCF4(GameEntity* entity) {
    f32 z = entity->transform.position.z;

    while (z < -200.0f || z > lbl_803381B0->period - 200.0f) {
        if (z < -200.0f) {
            z += lbl_803381B0->period;
        } else {
            z -= lbl_803381B0->period;
        }
    }
    if (z < 900.0f) {
        return 0;
    }
    if (z < 2100.0f) {
        return 1;
    }
    if (z < 3240.0f) {
        return 2;
    }
    return 3;
}
