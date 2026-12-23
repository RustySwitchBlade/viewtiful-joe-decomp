#include "game_entity.h"

void fn_80018DA8(GameEntity* entity) {
    u8 kind = entity->state94;

    entity->flags7A8 |= 0x100;
    if (kind == 0 || kind == 0xC2 || kind == 0xC3) {
        if (entity->state95 == 1) {
            entity->timer7DC = 80.0f;
        } else {
            entity->timer7DC = 240.0f;
        }
    } else if (kind == 0x14) {
        f32 base = 120.0f;
        entity->timer7DC = base - entity->state95 * 20.0f;
        if (entity->timer7DC < 30.0f) {
            entity->timer7DC = 30.0f;
        }
    } else if (kind == 8 || kind == 0x81) {
        entity->timer7DC = 60.0f;
    } else {
        entity->timer7DC = 240.0f;
    }
}
