#include "game_entity.h"

/* Returns 3 when y < 0, else 0/1/2 for z below 1800, within [1800, 3100], above 3100 */
int fn_80027DD4(GameEntity* entity) {
    if (entity->transform.position.y < 0.0f) {
        return 3;
    }
    if (entity->transform.position.z < 1800.0f) {
        return 0;
    }
    if (entity->transform.position.z > 3100.0f) {
        return 2;
    }
    return 1;
}
