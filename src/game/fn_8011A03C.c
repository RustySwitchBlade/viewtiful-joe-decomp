#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Block40 {
    u32 words[16];
} Block40;

extern u8 *lbl_80338100;
void memcpy();

void fn_8011A03C(void)
{
    u8 *save = AT(u8 *, lbl_80338100, 0x58);
    u8 *slot = save + 0x2800 + AT(s32, lbl_80338100, 0x68) * 0x400;
    u8 *g;

    memcpy((u8 *)lbl_803381B0 + 0xE0, slot + 0x18, 0x24);
    memcpy((u8 *)lbl_803381B0 + 0x14C, slot + 0x7C, 0x18);
    memcpy((u8 *)lbl_803381B0 + 0x730, slot + 0x94, 0x318);
    AT(Block40, lbl_803381B0, 0x104) = AT(Block40, slot, 0x3C);
    g = (u8 *)lbl_803381B0;
    AT(u32, g, 0xD4) = AT(u16, g, 0xD6) + (AT(u32, slot, 0x10) & 0xFFFF0000);
    AT(u32, g, 0xDC) = AT(u32, slot, 0x14);
    AT(u32, g, 0xD4) |= AT(u16, save, 0x240A);
}
