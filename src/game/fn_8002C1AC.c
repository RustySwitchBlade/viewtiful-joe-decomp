#include "game_entity.h"

extern const f32 lbl_801F8628[16];
void fn_800A1B68(GameEntity* entity);

static inline void fn_80032CB8(GameEntity* entity) {
    entity->timer7DC = lbl_801F8628[0];
    fn_800A1B68(entity);
}
extern void (*lbl_802156AC[])(GameEntity* entity);

void fn_8002C1AC(GameEntity* entity) {
    if (entity->flags8C & 0x10) {
        entity->flags8C = (entity->flags8C | 0x9700) & ~0x10;
        entity->flags7A8 &= ~0x10;
        entity->object774->flagsD0 &= ~0x1000;
    }
    if (!(entity->flags8C & 0x8000)) {
        entity->flags8C |= 0x8000;
        entity->flags7A8 &= ~0x10;
    }
    fn_80032CB8(entity);
    entity->flags7A8 &= ~0x100;
    entity->flags7A8 &= ~0x20;
    lbl_802156AC[entity->state91](entity);
}
