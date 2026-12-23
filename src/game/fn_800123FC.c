#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_802140FC[];
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);
void fn_800A1B68(GameEntity* entity);

void fn_800123FC(GameEntity* entity) {
    entity->flags7A8 &= ~0x1000;
    entity->flags8C = (entity->flags8C & 0xFD6FFFEF) | 0x704;
    entity->alpha277 = 0xFF;
    if (entity->state92 == 0) {
        if (entity->state94 == 0x4C) {
            entity->flags17C = (entity->flags17C & 0xFC3FFFFF) | 0xC000;
        } else if (entity->state94 == 0xF) {
            entity->flags17C &= 0xFFFF0FFF;
            if (entity->state95 == 1) {
                entity->flags17C |= 0x8000;
            }
            if (entity->state95 == 2) {
                entity->flags17C |= 0x2000;
            }
        } else {
            fn_80018CF0(entity, 0, 0);
        }
    }
    lbl_802140FC[entity->state91](entity);
    entity->timer7DC -= 1.0f;
    if (entity->timer7DC <= 0.0f) {
        fn_800A1B68(entity);
        entity->timer7DC = 0.0f;
        entity->flags7A8 &= ~0x100;
    }
}
