#include "game_entity.h"

void fn_8002DDA0(GameEntity* entity, int a, int b);
void fn_8002F854(GameEntity* entity);

void fn_8002F810(GameEntity* entity) {
    if (entity->transform.position.y < 550.0f) {
        fn_8002DDA0(entity, 1, 2);
    } else {
        fn_8002F854(entity);
    }
}
