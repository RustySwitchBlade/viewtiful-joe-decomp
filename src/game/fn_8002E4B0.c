#include "game_entity.h"

extern void (*lbl_80215864[])(GameEntity* entity);
extern u8 lbl_8021618C[], lbl_802161C4[], lbl_802161FC[], lbl_80216234[], lbl_8021626C[];
void fn_800DD9A0(GameEntity* entity, const void* table);

void fn_8002E4B0(GameEntity* entity) {
    entity->value2E8 = 650.0f;
    if (entity->flags9B6 & 1) {
        entity->state830 = 0xFF;
    }
    lbl_80215864[entity->state91](entity);
    if (lbl_802C6280.value110C <= 0 && (entity->flags9B6 & 1)) {
        fn_800DD9A0(entity, lbl_802161FC);
        fn_800DD9A0(entity, lbl_8021618C);
        fn_800DD9A0(entity, lbl_802161C4);
        fn_800DD9A0(entity, lbl_802161FC);
        fn_800DD9A0(entity, lbl_80216234);
        fn_800DD9A0(entity, lbl_8021626C);
    }
    if (entity->valueFAC <= 0x5DB) {
        entity->mode9BA = 2;
    } else if (entity->valueFAC <= 0xF9F) {
        entity->mode9BA = 1;
    } else {
        entity->mode9BA = 0;
    }
}
