#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_800BD6F8(u8 *effect)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    u8 *owner = AT(u8 *, effect, 0x250);
    if (owner == 0) {
        fn_800FE8C0(effect, 3, 0);
        return;
    }
    if ((AT(u32, owner, 0x90) & 0xFFFF0000) != 0x01080000 || owner[0x92] > 3) {
        fn_800FE8C0(effect, 1, 1);
        return;
    }
    if (effect[0x277] < 110.0f) {
        effect[0x277] = step * 6.0f + effect[0x277];
        if (effect[0x277] > 110.0f) effect[0x277] = 0x6E;
    }
}
