#include "game_entity.h"

void fn_8003D1DC(GameEntity* entity, int enable) {
    if (enable) {
        entity->flags17C &= ~0x01000000;
        entity->flags17C |= 0xDE800000;
        entity->flags17C &= ~0x007F0000;
    } else {
        entity->flags17C &= ~0xC0000000;
        entity->flags17C &= ~0x1C000000;
        entity->flags17C |= 0x02000000;
        entity->flags17C &= ~0x01000000;
        entity->flags17C |= 0x00800000;
        entity->flags17C &= ~0x00400000;
        entity->flags17C |= 0x003F0000;
    }
}
