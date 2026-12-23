#include "game.h"

s32 fn_8018A114(GameVec3 *position, s32 index);
void fn_8018D940(GameEntity *entity, s32 a, s32 b);

/*
 * Calls fn_8018D940 for the entity when fn_8018A114 returns nonzero for vector19C and the index or, with index -1,
 * when vector19C is at or below the height at 0x52424 of the global work block.
 */
void fn_8018D8C0(GameEntity *entity, s32 index)
{
    s32 hit = 0;

    if (index == -1) {
        if (entity->vector19C.y <= *(f32 *)((u8 *)lbl_803381B0 + 0x52424)) {
            hit = 1;
        }
    } else if (fn_8018A114(&entity->vector19C, index)) {
        hit = 1;
    }
    if (hit) {
        fn_8018D940(entity, 2, 0);
    }
}
