/* Three entry tables in Game, filled by fn_80117934 from the record lists of one RecordSet, and for each table a
 * function that returns the size of the entry with a given id.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    u16 id;
    u8 pad2[0x12];
    s32 size14;
} Entry;

typedef struct {
    s32 count;
    s32 unk4;
    Entry *entries;
} EntryTable;

typedef struct {
    s32 count0;
    void *records4;
    s32 count8;
    void *recordsC;
    s32 count10;
    void *records14;
} RecordSet;

typedef struct {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0xC8C - 0x161];
    s8 indexC8C;
    s8 indexC8D;
    u8 padC8E[0xCA4 - 0xC8E];
    EntryTable tableCA4;
    EntryTable tableCB0;
    EntryTable tableCBC;
    Entry entriesCC8[64];
    Entry entries12C8[56];
    Entry entries1808[16];
    u8 pad1988[0x52433 - 0x1988];
    u8 value52433;
} Game;

extern Game *lbl_803381B0;
extern RecordSet *lbl_8023AEA4[][7];

void *memset();
void fn_801178F8(EntryTable *table, s32 count, s32 from, s32 to);
void fn_80117934(EntryTable *table, void *records, s32 count);
void fn_8009F25C(void);
void fn_800F4C28(void);

/* Clears and fills the three tables. For indices 6 and 4, one or two entries of tableCB0 also get a new id, depending on
 * value160.
 */
void fn_80117C3C(RecordSet *set) {
    lbl_803381B0->value52433 = 3;

    memset(&lbl_803381B0->tableCB0, 0, sizeof(EntryTable));
    memset(lbl_803381B0->entries12C8, 0, sizeof(lbl_803381B0->entries12C8));
    lbl_803381B0->tableCB0.entries = lbl_803381B0->entries12C8;
    fn_80117934(&lbl_803381B0->tableCB0, set->records4, set->count0);
    fn_8009F25C();
    if (lbl_803381B0->indexC8C == 6 && lbl_803381B0->indexC8D == 4) {
        if (lbl_803381B0->value160 == 6 || lbl_803381B0->value160 == 8) {
            fn_801178F8(&lbl_803381B0->tableCB0, set->count0, 0xE8, 0xE6);
        } else if (lbl_803381B0->value160 == 7) {
            fn_801178F8(&lbl_803381B0->tableCB0, set->count0, 0xE8, 0xE7);
            fn_801178F8(&lbl_803381B0->tableCB0, set->count0, 0xE2, 0xE3);
        }
    }

    memset(&lbl_803381B0->tableCA4, 0, sizeof(EntryTable));
    memset(lbl_803381B0->entriesCC8, 0, sizeof(lbl_803381B0->entriesCC8));
    lbl_803381B0->tableCA4.entries = lbl_803381B0->entriesCC8;
    fn_80117934(&lbl_803381B0->tableCA4, set->recordsC, set->count8);
    fn_800F4C28();

    memset(&lbl_803381B0->tableCBC, 0, sizeof(EntryTable));
    memset(lbl_803381B0->entries1808, 0, sizeof(lbl_803381B0->entries1808));
    lbl_803381B0->tableCBC.entries = lbl_803381B0->entries1808;
    fn_80117934(&lbl_803381B0->tableCBC, set->records14, set->count10);
}

/* The size of the entry with this id in tableCB0, or 0 */
s32 fn_80117DDC(int id) {
    Game *game = lbl_803381B0;
    s32 i;
    s32 count = lbl_8023AEA4[game->indexC8C][game->indexC8D]->count0;
    Entry *entry = game->tableCB0.entries;

    for (i = 0; i < count; i++, entry++) {
        if (entry->id == id) return entry->size14;
    }
    return 0;
}

/* The size of the entry with this id in tableCA4, or 0 */
s32 fn_80117E48(int id) {
    Game *game = lbl_803381B0;
    s32 i;
    s32 count = lbl_8023AEA4[game->indexC8C][game->indexC8D]->count8;
    Entry *entry = game->tableCA4.entries;

    for (i = 0; i < count; i++, entry++) {
        if (entry->id == id) return entry->size14;
    }
    return 0;
}

/* The size of the entry with this id in tableCBC, or 0 */
s32 fn_80117EB4(int id) {
    Game *game = lbl_803381B0;
    s32 i;
    s32 count = lbl_8023AEA4[game->indexC8C][game->indexC8D]->count10;
    Entry *entry = game->tableCBC.entries;

    for (i = 0; i < count; i++, entry++) {
        if (entry->id == id) return entry->size14;
    }
    return 0;
}
