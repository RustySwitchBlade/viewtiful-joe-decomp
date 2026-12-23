#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_8008DEFC(void *thing)
{
    void *game = lbl_803381B0;
    AT(u32, thing, 0x8C) &= ~0x700;
    AT(u32, thing, 0x8C) &= ~0x40000;
    AT(u32, game, 0xAAC) &= ~0x08000000;
    fn_800FE8C0(thing, 1, 0);
}
