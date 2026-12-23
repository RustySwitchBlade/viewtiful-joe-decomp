#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80214994[];
void fn_800A2260(GameEntity* entity);

/* Runs the state handler, then sets state830 unless kind 0x0105 has valueF4 >= 60 */
void fn_800196C8(GameEntity* entity) {
    u8 state;
    u8 value;

    if ((s16)entity->value1050 > 0) {
        fn_800A2260(entity);
    }
    lbl_80214994[entity->state91](entity);
    state = entity->state91;
    if ((*(u32*)&entity->kind90 & 0xFFFF0000) == 0x01050000 && *(f32*)((u8*)entity + 0xF4) >= 60.0f) {
        return;
    }
    if (entity->flag7D0 != 0 && state != 9) {
        value = 0xFF;
    } else if (state == 10) {
        value = 0xFF;
    } else {
        value = 0;
    }
    entity->state830 = value;
}
