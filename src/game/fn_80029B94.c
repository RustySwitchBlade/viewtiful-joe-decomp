#include "game_entity.h"

int fn_8002DCF4(GameEntity* entity);
u32 fn_8019D630(void);
extern GameVec3 lbl_802153E8[];

/* Picks a new target from an 11-entry block of lbl_802153E8, avoiding the current one */
void fn_80029B94(GameEntity* entity) {
    int zone = fn_8002DCF4(&lbl_802C6280);
    int index;

    if (entity->state91 != 7) {
        if (zone & 1) {
            goto pick;
        }
    } else if (zone & 1) {
        goto flip;
    }
    zone = 3;
    if (fn_8019D630() & 1) {
        zone = 1;
    }
    goto pick;
flip:
    zone ^= 2;
pick:
    zone *= 11;
    index = (u8)(fn_8019D630() % 11);
    if (entity->index9B8 == zone + index) {
        index++;
        index = index > 5 ? 0 : index;
    }
    entity->index9B8 = zone + index;
    entity->target7B8 = lbl_802153E8[zone + index];
}
