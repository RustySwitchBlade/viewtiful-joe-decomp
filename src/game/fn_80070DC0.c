#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_8009F844(s32);
void fn_800EA618(void *, s32, s32);

void fn_80070DC0(void *thing)
{
    s32 value;
    AT(u32, thing, 0x8C) &= ~0x700;
    value = fn_8009F844(AT(u8, thing, 0x94) - 1);
    fn_800EA618((u8 *)thing + 0x250, value, 0);
    AT(u8, thing, 0x90)++;
}
