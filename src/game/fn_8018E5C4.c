#include "game.h"

void fn_8018E65C(GameEntity *, s32, s32, s32);

void fn_8018E5C4(s32 arg0, s32 arg1, s32 arg2) {
    GameEntity *entities[0x100];
    s32 count;
    s16 index;
    GameEntity *entity;
    u8 state;

    count = fn_800EA708(entities, 0x22003, 0x20000080);
    index = 0;
    if (index < count) {
        do {
            entity = entities[index];
            state = entity->state97;
            if (state == 1 || state == 3) {
                fn_8018E65C(entity, arg0, arg1, arg2);
            }
            index = (s16)(index + 1);
        } while (index < count);
    }
}
