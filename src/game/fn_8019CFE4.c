#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Params {
    s16 search;
    u16 values2[4];
    u16 flags;
    u16 valueC, valueE;
    u32 value10;
    u16 values14[4];
    u16 values1C[4];
    GameVec3 vector24;
    f32 value30, value34;
    GameVec3 vector38;
    f32 value44, value48;
} Params;

typedef struct Slot {
    u8 pad0[0x8C];
    u32 flags;
    u8 pad90[0x94 - 0x90];
    u8 value94, value95;
    u8 pad96[0x98 - 0x96];
    s16 index;
    u8 pad9A[0xB4 - 0x9A];
    u16 valueB4;
    u8 padB6[0xD6 - 0xB6];
    u16 valuesD6[4];
    u16 valueDE, valueE0, valueE2;
    u32 valueE4;
    u16 valuesE8[4];
    u16 valuesF0[4];
    GameVec3 vectorF8;
    f32 value104, value108;
    GameVec3 vector10C;
    f32 value118, value11C;
} Slot;

void *memset();

/* Takes a slot of the game's pool at 0x30 and fills it in from params: the first free one if params->search is set,
   else slot 0. The arrays are indexed by the game's byte 0xF1. Returns 0 when there is no slot. */
Slot *fn_8019CFE4(Params *params)
{
    s16 count = AT(s16, lbl_803381B0, 0x66);
    s16 i;
    Slot *slot;
    if (params->search) {
        for (i = 0; i < count; i++) {
            slot = &AT(Slot *, lbl_803381B0, 0x30)[i];
            if (!(slot->flags & 1)) break;
        }
    } else {
        i = 0;
        slot = &AT(Slot *, lbl_803381B0, 0x30)[i];
    }
    if (i >= count) return 0;
    memset(slot, 0, sizeof(Slot));
    if (params->flags & 0x80) slot->value95 = 1;
    if (params->flags & 0x40) slot->value95 = 2;
    slot->flags = 1;
    slot->value94 = params->flags & 0x3F;
    slot->valueB4 = params->values2[AT(s8, lbl_803381B0, 0xF1)];
    slot->valuesD6[AT(s8, lbl_803381B0, 0xF1)] = params->values2[AT(s8, lbl_803381B0, 0xF1)];
    slot->valueDE = params->flags & ~0xC0;
    slot->valueE2 = params->valueE;
    slot->valueE4 = params->value10;
    slot->valueE0 = params->valueC;
    slot->valuesE8[AT(s8, lbl_803381B0, 0xF1)] = params->values14[AT(s8, lbl_803381B0, 0xF1)];
    slot->valuesF0[AT(s8, lbl_803381B0, 0xF1)] = params->values1C[AT(s8, lbl_803381B0, 0xF1)];
    slot->vectorF8 = params->vector24;
    slot->value104 = params->value30;
    slot->value108 = params->value34;
    slot->vector10C = params->vector38;
    slot->value118 = params->value44;
    slot->value11C = params->value48;
    slot->index = i;
    return slot;
}
