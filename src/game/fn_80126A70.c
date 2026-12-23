#include "game.h"

typedef struct SoundEntry {
    u8 pad0[0xE];
    u16 link;
    u8 pad10[8];
} SoundEntry;

typedef struct SoundBank {
    s32 count;
    SoundEntry *entries;
    u8 pad8[0x18];
} SoundBank;

extern SoundBank lbl_802DDEB4[];

/* An entry with a non-zero link stands for another one: bank in the top four bits, index in the low twelve.
   Follows the links and returns the last entry. */
SoundEntry *fn_80126A70(u32 bank, u32 index) {
    for (;;) {
        SoundEntry *entry = lbl_802DDEB4[bank].entries;
        u32 link;

        entry += index;
        link = entry->link;
        if (link == 0) {
            return entry;
        }
        bank = link >> 12;
        index = link & 0xFFF;
    }
}
