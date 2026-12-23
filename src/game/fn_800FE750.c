#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800FE750(u8 *entity, u32 low, u32 high)
{
    u8 *motion = entity + 0xCC;
    if (entity[0x796] == 0 && low <= (u32)AT(f32, motion, 0x28) && (u32)AT(f32, motion, 0x28) <= high) {
        return 1;
    }
    return 0;
}
