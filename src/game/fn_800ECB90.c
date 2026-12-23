#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019C7CC(void *);

void fn_800ECB90(u8 *effect)
{
    u8 *owner = AT(u8 *, effect, 0x250);
    u8 state;

    if ((AT(u32, owner, 0x90) & 0xFFFF0000) == 0x01030000) {
        state = owner[0x92];
        if (state == 4 || state == 8 || state == 9) {
            effect[0x277] = effect[0x277] + 10.0f;
            if (effect[0x277] > 88.0f) {
                effect[0x277] = 88;
            }
            AT(u32, effect, 0x8C) |= 4;
        } else {
            effect[0x277] = 0;
            AT(u32, effect, 0x8C) &= ~4;
        }
    } else {
        fn_8019C7CC(effect);
    }
}
