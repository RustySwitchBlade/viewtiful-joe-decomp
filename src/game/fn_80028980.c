#include "game_entity.h"

extern void (*lbl_80215618[])(GameEntity* entity);

void fn_80028980(GameEntity* entity) {
    s16 mode;

    lbl_80215618[entity->state91](entity);
    if (entity->valueFAC <= 0x534) {
        if (entity->mode9B4 != 2) {
            mode = 2;
            goto set;
        }
    } else if (entity->valueFAC <= 0xA69) {
        if (entity->mode9B4 != 1) {
            mode = 1;
        set:
            /* Volatile accesses preserve the observed store order; original spelling unknown. */
            ((volatile GameEntity*)entity)->flags9B6 = 0;
            ((volatile GameEntity*)entity)->mode9B4 = mode;
        }
    } else {
        entity->mode9B4 = 0;
    }
}
