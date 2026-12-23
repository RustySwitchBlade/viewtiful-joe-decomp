/* Fills a table with one entry per record: looks the record's files up in the archive, has the listed
 * models and the textures relocated, sets up a sound bank when the record has one, and adds up a size from the
 * model files' counts and the record's own.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    u8 pad0[0x38];
    u16 count38;
    u16 count3A;
} ModelFile;

typedef struct {
    u32 count;
    u32 offsets[1]; /* from the start of this list */
} ModelList;

typedef struct {
    u16 id;
    u16 bank;
    ModelList *models;
    void *textures;
    void *fileC;
    void *file10;
    s32 size14;
} Entry;

typedef struct {
    s32 count;
    s32 unk4;
    Entry *entries;
} EntryTable;

/* The indices count words of the archive; 0: none */
typedef struct {
    u16 unk0;
    u16 id;
    s32 models;
    s32 textures;
    s32 fileC;
    s32 file10;
    s32 bankData;
    s32 bank;
    s32 size1C;
} Record;

typedef struct {
    u8 pad0[0x10];
    u32 data10;
    u8 pad14[0x20 - 0x14];
} SoundBank;

typedef struct {
    u8 pad0[0xA5C];
    u32 *archiveA5C;
    u32 baseA60;
    u8 padA64[0x52433 - 0xA64];
    u8 bankCount52433;
} Game;

extern Game *lbl_803381B0;
extern SoundBank lbl_802DDEB4[];

void fn_801A4B78(ModelFile *);
void fn_801A4BD8(void *);
void fn_801269BC(s32, void *);

#define ALIGN32(n) (((n) + 31) & ~31)
#define ARCHIVE_FILE(index) ((index) ? (void *)(archive[index] + (u32)archive) : 0)

void fn_80117934(EntryTable *table, Record *records, s32 count) {
    s32 i;
    u32 *archive = lbl_803381B0->archiveA5C;
    u32 base = lbl_803381B0->baseA60;

    table->count = count;
    for (i = 0; i < count; i++) {
        Record *record = &records[i];
        ModelList *models;
        ModelList *sized;

        table->entries[i].id = record->id;
        table->entries[i].models = ARCHIVE_FILE(record->models);
        table->entries[i].textures = ARCHIVE_FILE(record->textures);
        table->entries[i].fileC = ARCHIVE_FILE(record->fileC);
        table->entries[i].file10 = ARCHIVE_FILE(record->file10);

        models = table->entries[i].models;
        if (models != 0) {
            u32 j;

            for (j = 0; j < models->count; j++) {
                fn_801A4B78((ModelFile *)(models->offsets[j] + (u32)models));
            }
        }
        if (table->entries[i].textures != 0) fn_801A4BD8(table->entries[i].textures);

        if (record->bank != 0 && record->bankData != 0 && lbl_803381B0->bankCount52433 < 32) {
            SoundBank *bank = &lbl_802DDEB4[lbl_803381B0->bankCount52433];

            bank->data10 = archive[record->bankData] + base;
            fn_801269BC(lbl_803381B0->bankCount52433, (void *)(archive[record->bank] + (u32)archive));
            table->entries[i].bank = lbl_803381B0->bankCount52433;
            lbl_803381B0->bankCount52433++;
        }

        sized = table->entries[i].models;
        table->entries[i].size14 = 0;
        if (sized != 0) {
            u32 k;

            for (k = 0; k < sized->count; k++) {
                ModelFile *file = (ModelFile *)(sized->offsets[k] + (u32)sized);

                table->entries[i].size14 += ALIGN32(file->count38 * 6);
                table->entries[i].size14 += ALIGN32(file->count38 * 6);
                table->entries[i].size14 += ALIGN32(file->count38 * 2);
                table->entries[i].size14 += ALIGN32(file->count3A * 6);
            }
        }
        table->entries[i].size14 += record->size1C;
    }
}
