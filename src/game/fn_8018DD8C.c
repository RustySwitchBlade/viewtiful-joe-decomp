#include "game.h"

void fn_8018DE0C(GameEntity *);

void fn_8018DD8C(void) {
    GameEntity *objects[256];
    s16 i;
    s32 count;
    u8 state;

    i = 0;
    count = fn_800EA708(objects, 0x22003, 0x100080);
    while (i < count) {
        state = objects[i]->state97;
        if ((state == 1) || (state == 3)) {
            fn_8018DE0C(objects[i]);
        }
        i = (s16)(i + 1);
    }
}
