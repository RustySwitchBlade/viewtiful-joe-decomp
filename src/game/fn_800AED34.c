#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8003B2D8(void);
void fn_800B32FC(void *, void (*)(void), s32, s32);
void fn_8003BF24(void *);

void fn_800AED34(void *thing)
{
    if (AT(u8, thing, 0x92) == 0) fn_800B32FC(thing, fn_8003B2D8, 1000, 0);
    fn_8003BF24(thing);
}
