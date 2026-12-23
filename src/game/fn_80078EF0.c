#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8021A3BC[];
extern u8 lbl_8021A3F4[];
void fn_800DD9A0(void *, void *);

void fn_80078EF0(void *thing)
{
    AT(u32, thing, 0x8C) = (AT(u32, thing, 0x8C) & ~0x700) | 0x200000;
    fn_800DD9A0(thing, lbl_8021A3BC);
    fn_800DD9A0(thing, lbl_8021A3F4);
    AT(u16, thing, 0xFAC) = 1000;
    AT(u16, thing, 0x9C) = 180;
    AT(GameVec3, thing, 0x7AC) = AT(GameVec3, thing, 0x60);
    AT(u8, thing, 0x830) = 0;
    AT(u32, thing, 0x7A8) = 1;
    AT(u8, thing, 0x90)++;
}
