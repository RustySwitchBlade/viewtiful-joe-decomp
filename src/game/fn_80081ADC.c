#include "game.h"
#include "game_entity.h"

extern void (*lbl_8021AF88[])(GameEntity *);

/* While state95 is 0 and timerAC is at least 420, lowers value274, value275 and value276 by the time step, to no less
   than 90. Then calls the state91 handler. */
void fn_80081ADC(GameEntity *entity) {
    if (entity->state95 == 0) {
        u32 count = entity->timerAC;

        count /= 60;
        if (count > 6) {
            f32 dt = lbl_803381B0->value52484;

            entity->value274 -= dt;
            if (entity->value274 < 90) {
                entity->value274 = 90;
            }
            entity->value275 -= dt;
            if (entity->value275 < 90) {
                entity->value275 = 90;
            }
            entity->value276 -= dt;
            if (entity->value276 < 90) {
                entity->value276 = 90;
            }
        }
    }
    lbl_8021AF88[entity->state91](entity);
}
