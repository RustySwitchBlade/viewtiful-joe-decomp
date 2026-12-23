#include "game_entity.h"

void fn_8003474C(GameEntity* entity);
void fn_80034990(GameEntity* entity);

void fn_80034718(GameEntity* entity) {
    if (entity->state94 == 12) {
        fn_8003474C(entity);
    } else {
        fn_80034990(entity);
    }
}
