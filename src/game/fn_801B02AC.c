#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_801B02AC(void *thing, f32 x, f32 y, f32 z)
{
    if (thing != 0) {
        AT(f32, thing, 0xA8) = x;
        AT(f32, thing, 0xAC) = y;
        AT(f32, thing, 0xB0) = z;
    }
}
