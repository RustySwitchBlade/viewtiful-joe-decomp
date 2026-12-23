#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8011C894(s32 id)
{
    u8 *thing;
    for (thing = AT(u8 *, lbl_803381B0, 0xC); thing < AT(u8 *, lbl_803381B0, 0xC) + AT(u32, lbl_803381B0, 0x40) * 0x7C8; thing += 0x7C8) {
        if ((AT(u32, thing, 0x8C) & 3) == 3 && AT(u16, thing, 0x7B8) == id) return thing;
    }
    return 0;
}
