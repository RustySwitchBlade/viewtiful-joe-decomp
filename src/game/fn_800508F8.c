#include "game.h"

/* Sets mode9B4 from timer9D4 and clears value9DC, state1041 and value1050. */
void fn_800508F8(GameEntity* entity) {
    entity->flags17C &= ~0x04000000;
    if (entity->timer9D4 <= 0.0f) {
        entity->mode9B4 = 0;
    } else {
        entity->mode9B4 = 2;
    }
    entity->flags9B6 |= 2;
    entity->flags7A8 &= ~0x10;
    entity->value9DC = 0.0f;
    entity->value1050 = 0;
    entity->state1041 = 0;
}
