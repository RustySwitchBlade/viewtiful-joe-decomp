#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Slot { u32 flags; u8 pad4[0x2C - 4]; } Slot;

void *memset();

/* Takes the first free one of the 64 slots of the game's pool at 0x1DE4, clears it and marks it used; 0 when all
   are taken. */
Slot *fn_8019CD00(void)
{
    s16 count = 0x40;
    s16 i;
    Slot *slot;
    for (i = 0; i < count; i++) {
        slot = &AT(Slot *, lbl_803381B0, 0x1DE4)[i];
        if (!(slot->flags & 1)) break;
    }
    if (i >= count) return 0;
    memset(slot, 0, sizeof(Slot));
    slot->flags = 1;
    return slot;
}
