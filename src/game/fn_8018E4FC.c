#include "game.h"

s32 fn_8018A114(GameVec3 *position, s32 index);

/*
 * For every listed entity whose state97 is 1 or 3 and for which fn_8018A114 returns nonzero for vector19C and the
 * index, sets bit 0x200 (which == 0) or 0x400 of flags174.
 */
void fn_8018E4FC(s32 index, s32 which)
{
    GameEntity *entities[256];
    GameEntity *entity;
    s16 i;
    s32 count;

    i = 0;
    count = fn_800EA708(entities, 0x22003, 0x20000080);
    while (i < count) {
        entity = entities[i];
        if (entity->state97 == 1 || entity->state97 == 3) {
            if (fn_8018A114(&entity->vector19C, index)) {
                if (which == 0) {
                    entity->flags174 |= 0x200;
                } else {
                    entity->flags174 |= 0x400;
                }
            }
        }
        i++;
    }
}
