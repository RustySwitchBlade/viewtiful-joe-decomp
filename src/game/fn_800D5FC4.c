#include "game.h"

/* One entry of the table at Game+0x30, 0x120 bytes. */
typedef struct Entry {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94; /* indexes lbl_80221254 */
    u8 value95;
    u8 pad96[0x99 - 0x96];
    s8 value99;
    u8 pad9A[0xB6 - 0x9A];
    u16 orderB6;
    u8 padB8[0xBC - 0xB8];
    u32 flagsBC;
    u8 padC0[0xE0 - 0xC0];
    u16 bitE0; /* a bit number in bitsAB0, or 0xFFFF for none */
    u8 padE2[0x120 - 0xE2];
} Entry;

/* The bit arrays start with the top bit of their first word. The lengths of bits144 and bitsC5C are not known; they
   are declared up to the next known field. */
typedef struct {
    u8 pad0[0x30];
    Entry *entries30;
    u8 pad34[0x64 - 0x34];
    s32 count64;
    u8 pad68[0x144 - 0x68];
    u32 bits144[(0xA70 - 0x144) / 4];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xAB0 - 0xA78];
    u32 bitsAB0[8];
    u8 padAD0[0xAF4 - 0xAD0];
    s8 valueAF4;
    u8 padAF5;
    u16 countAF6;
    u8 padAF8[0xB00 - 0xAF8];
    Entry entryB00;
    u8 padC20[0xC5C - 0xC20];
    u32 bitsC5C[(0xC78 - 0xC5C) / 4];
} EntryGame;

#define GAME ((EntryGame *)lbl_803381B0)
#define TEST_BIT(bits, n) ((bits)[(n) >> 5] & (0x80000000 >> ((n) & 31)))

extern void (*lbl_80221254[])(Entry *);

void fn_800D5664(Entry *);

/* Does nothing while bit 0x8000 of flagsA70 is set. Skips the entries whose flagsBC has 2 set, runs the handler of
   every active one (both low bits of flags8C set) and activates the others whose bit in bitsAB0 or bitsC5C is set, if
   state94 is not 0 and their bit in bits144 is clear, numbering those whose value95 is not 1 in orderB6; then runs
   entryB00 if it is active. */
void fn_800D5FC4(void) {
    s16 i = 0;
    s32 start = 0;
    s32 value = -1;
    Entry *extra = &GAME->entryB00;
    Entry *entry;

    if (GAME->flagsA70 & 0x8000) {
        return;
    }
    for (entry = GAME->entries30; entry < GAME->entries30 + GAME->count64; entry++, i++) {
        if (entry->flagsBC & 2) {
            continue;
        }
        if ((entry->flags8C & 3) == 3) {
            lbl_80221254[entry->state94](entry);
            value = entry->value99;
        } else if (entry->state94 != 0 && !TEST_BIT(GAME->bits144, i)) {
            if (entry->bitE0 != 0xFFFF && TEST_BIT(GAME->bitsAB0, entry->bitE0)) {
                start = 1;
            }
            if (TEST_BIT(GAME->bitsC5C, i)) {
                start = 1;
            }
            if (start) {
                GAME->flagsA70 &= ~0x400;
                GAME->flagsA74 |= 0x04000000;
                entry->flags8C |= 3;
                if (entry->value95 != 1) {
                    entry->orderB6 = GAME->countAF6;
                    GAME->countAF6++;
                }
                start = 0;
            }
        }
    }
    if (value != -1) {
        GAME->valueAF4 = value;
    } else {
        GAME->valueAF4 = -1;
    }
    if ((extra->flags8C & 3) == 3) {
        fn_800D5664(extra);
    }
}
