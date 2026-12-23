#include "game.h"

typedef struct Part {
    u8 pad0[8];
    u32 offset8;
    u8 padC[0x23 - 0xC];
    u8 done23;
} Part;
typedef struct Entry {
    Part *part;
    u32 unk4;
} Entry;
typedef struct Table {
    u32 unk0;
    u32 count;
    Entry *entries;
} Table;

/* Turns a table's offsets into addresses, once: the table's own list, each entry's part,
   and each part's own offset (a part can be shared, so it carries a done mark). */
void fn_801A4BD8(Table *table)
{
    u32 i;
    if ((s32)table->entries < 0) return;
    table->entries = (Entry *)((u32)table->entries + (u32)table);
    for (i = 0; i < table->count; i++) {
        if (table->entries[i].part != 0) {
            table->entries[i].part = (Part *)((u32)table->entries[i].part + (u32)table);
            if (table->entries[i].part->done23 == 0) {
                table->entries[i].part->offset8 += (u32)table;
                table->entries[i].part->done23 = 1;
            }
        }
    }
}
