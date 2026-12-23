#include "game_entity.h"

extern void (*lbl_80214FC4[])(GameEntity* entity);
void fn_800A1B68(GameEntity* entity);

void fn_800276F8(GameEntity* entity) {
    lbl_80214FC4[entity->state91](entity);
    if ((entity->timer7DC -= 1.0f) <= 0.0f) {
        fn_800A1B68(entity);
        entity->timer7DC = 0.0f;
        entity->flags7A8 &= ~0x100;
    }
}
