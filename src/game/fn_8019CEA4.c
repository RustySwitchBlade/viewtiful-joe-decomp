#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Params { s32 index; u32 flags; u32 value8; s32 valueC; } Params;

typedef struct Slot {
    u8 pad0[0x8C];
    u32 flags;
    u8 pad90[0x98 - 0x90];
    s16 index;
    u8 pad9A[0xCF - 0x9A];
    s8 valueCF;
    u8 padD0[0x19C - 0xD0];
    s8 value19C;
    u8 pad19D[0x200 - 0x19D];
    u32 value200;
    u8 pad204[0x208 - 0x204];
} Slot;

void *memset();

/* Takes a slot of the game's pool at 0x20 and fills it in: the slot params->index names, or the first free one for -1.
   Returns 0 when there is none. */
Slot *fn_8019CEA4(Params *params)
{
    s16 count = AT(s16, lbl_803381B0, 0x56);
    s16 i;
    Slot *slot;
    if (params->index == -1) {
        for (i = 0; i < count; i++) {
            slot = &AT(Slot *, lbl_803381B0, 0x20)[i];
            if (!(slot->flags & 1)) break;
        }
    } else {
        i = params->index;
        slot = &AT(Slot *, lbl_803381B0, 0x20)[i];
    }
    if (i >= count) return 0;
    memset(slot, 0, sizeof(Slot));
    slot->flags = params->flags | 1;
    slot->value200 = params->value8;
    slot->index = i;
    slot->valueCF = params->valueC;
    slot->value19C = -1;
    return slot;
}
