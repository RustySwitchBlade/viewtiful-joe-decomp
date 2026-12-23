#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Slot { u32 flags; u8 pad4[0x54 - 4]; } Slot;

void *memset();

Slot *fn_8019CDCC(void)
{
    s16 count = AT(s16, lbl_803381B0, 0x52);
    s16 i;
    Slot *slot;
    for (i = 0; i < count; i++) {
        slot = &AT(Slot *, lbl_803381B0, 0x1C)[i];
        if (!(slot->flags & 1)) break;
    }
    if (i >= count) return 0;
    memset(slot, 0, sizeof(Slot));
    slot->flags = 1;
    return slot;
}
