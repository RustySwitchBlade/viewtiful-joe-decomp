#include "game.h"

typedef struct Dealer {
    u8 pad0[0x2AC];
    u8 order[8];
    u8 slots[11];
    u8 count;
} Dealer;

u32 fn_8019D630(void);

void fn_800F6B54(Dealer *d, s32 set)
{
    u8 table[3][6] = {
        {0x0A, 0x0C, 0x06, 0x08, 0x0B, 0x09},
        {0x06, 0x07, 0x08, 0x00, 0x00, 0x00},
        {0x0A, 0x06, 0x07, 0x08, 0x00, 0x00},
    };
    u8 slot;
    s16 i;
    s32 n;

    for (i = 0; i <= 5; i++) {
        d->order[i] = i;
        d->slots[i] = 0;
    }
    n = 6;
    for (i = 0; i < n; i++) {
        slot = fn_8019D630() % 6;
        for (;;) {
            if (d->slots[slot] == 0) {
                d->slots[slot] = table[set][i];
                break;
            }
            if (++slot > 5) {
                slot = 0;
            }
        }
    }
    d->count = n;
}
