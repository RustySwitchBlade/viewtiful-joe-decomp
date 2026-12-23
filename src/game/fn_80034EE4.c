#include "game_entity.h"

extern void (*lbl_80216924[])(GameEntity* entity);

void fn_80034EE4(GameEntity* entity) {
    if (entity->flags8C & 0x10) {
        entity->flags8C = (entity->flags8C | 0x9700) & ~0x10;
    }
    entity->flags7A8 &= ~0x100;
    entity->flags7A8 &= ~0x20;
    entity->flagsA14 &= 0x7FF747FF;
    if (entity->state94 != 12) {
        entity->flags17C = (((entity->flags17C & ~0x00800000) | 0x01400000) & ~0x00200000);
    }
    lbl_80216924[entity->state91](entity);
}
