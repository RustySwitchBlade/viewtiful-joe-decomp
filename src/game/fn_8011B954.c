/* Sets up the area chosen by Game+0xC8C and 0xC8D: takes a position and the clear colour from its record in
 * lbl_8023B7C4, clears the arrays at Game+0xC and 0x1C, points Game at the parts of the archive at Game+0xA50 and
 * has fn_8011BCA8 build the objects placed in it behind the 0xA000 bytes at fn_800E3114's address.
 * Field names describe the accesses only.
 */
#include "game.h"

typedef struct {
    u8 r, g, b, a;
} Color;

typedef struct {
    s32 value0;
    Color clearColor;
    GameVec3 position;
    const char *name;
} StageRecord;

typedef struct {
    u8 pad0[0x20];
    u8 link20[0xC];
} Record2C;

typedef struct {
    u8 pad0[0x28];
    u8 link28[0x60 - 0x28];
} Record60;

typedef struct {
    u8 pad0[0x10];
    void *base10;
} StageHeader;

typedef struct {
    u32 offset;
    u32 unk4;
} ArchiveEntry;

typedef struct {
    u32 count;
    ArchiveEntry entries[13];
} Archive;

typedef struct {
    u8 data[0x7C8];
} Entry7C8;

typedef struct {
    u8 data[0x54];
} Entry54;

typedef struct {
    u8 pad0[0xC];
    Entry7C8 *entriesC;
    u8 pad10[0x1C - 0x10];
    Entry54 *entries1C;
    u8 pad20[0x40 - 0x20];
    u32 countC;
    u8 pad44[0x50 - 0x44];
    u32 count1C;
    u8 pad54[0x14C - 0x54];
    GameVec3 position14C;
    u8 pad158[0x15C - 0x158];
    u8 flag15C;
    u8 pad15D[0xA50 - 0x15D];
    Archive *archive;
    u8 padA54[0xA70 - 0xA54];
    u32 flagsA70;
    u8 padA74[0xC74 - 0xA74];
    void *dataC74;
    u8 padC78[0xC80 - 0xC78];
    void *dataC80;
    u8 padC84[0xC8C - 0xC84];
    s8 stage;
    s8 area;
    u8 padC8E[0xC90 - 0xC8E];
    StageHeader *header;
    u8 padC94[0xCA0 - 0xC94];
    Color clearColor;
    u8 padCA4[0x1DD4 - 0xCA4];
    s32 value1DD4;
    Record60 *records1DD8;
    Record60 *records1DDC;
    Record60 *records1DE0;
    Record2C *records1DE4;
    u8 pad1DE8[0x1DFC - 0x1DE8];
    f32 matrix1DFC[3][4];
    void *data1E2C;
    void *data1E30;
    u8 pad1E34[0x1EF4 - 0x1E34];
    void *data1EF4;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)
/* Entry i of the archive; uses the locals of fn_8011B954. */
#define ARCHIVE_DATA(i) ((void *)(entries[i].offset + (u32)archive))

extern StageRecord *lbl_8023B7C4[];

void GXSetCopyClear(Color color, u32 depth);
void PSMTXIdentity(f32 matrix[3][4]);
void *memset(void *ptr, int value, u32 size);
void *fn_80006DD8(void *base);
s32 fn_800DF83C(void *data, s32 arg1, s32 arg2);
u8 *fn_800E3114(void);
struct Block *fn_800E2DF8(s32 flags, u32 size);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
s32 fn_8011BCA8(void *list, void *models, void *table, u8 *buffer);

void fn_8011B954(void) {
    GameEntity *player = &lbl_802C6280;
    StageRecord *record;
    ArchiveEntry *entries;
    Archive *archive;
    Record2C *record2C;
    Record60 *record60;
    void *list;
    void *table;
    void *models;
    u8 *buffer;
    s32 size = 0;

    if (GAME->stage == 0 && GAME->area == 4) {
        GAME->flagsA70 |= 0x80000000;
    }
    if (GAME->stage == 3 && GAME->area == 1) {
        GAME->flagsA70 |= 0x80000000;
    }
    if (GAME->stage == 5 && GAME->area == 5) {
        GAME->flagsA70 |= 0x80000000;
    }
    record = &lbl_8023B7C4[GAME->stage][GAME->area];
    if (GAME->flag15C == 0) {
        GAME->position14C.y = record->position.y;
        GAME->position14C.z = record->position.z;
        GAME->position14C.x = record->position.x;
    }
    if (GAME->stage != 8) {
        GAME->flag15C = 0;
    }
    player->limit2E0 = 32000.0f;
    player->position184.y = player->transform.position.y = player->referenceY = GAME->position14C.y;
    GAME->clearColor = record->clearColor;
    GXSetCopyClear(GAME->clearColor, 0xFFFFFF);
    PSMTXIdentity(GAME->matrix1DFC);
    buffer = fn_800E3114();
    memset(GAME->entriesC, 0, GAME->countC * sizeof(Entry7C8));
    memset(GAME->entries1C, 0, GAME->count1C * sizeof(Entry54));

    archive = GAME->archive;
    entries = archive->entries;
    GAME->header = ARCHIVE_DATA(0);
    GAME->header->base10 = buffer;
    fn_80006DD8(buffer);
    size += 0xA000;

    GAME->records1DE4 = ARCHIVE_DATA(1);
    for (record2C = GAME->records1DE4; record2C < GAME->records1DE4 + 64; record2C++) {
        fn_800EA618(record2C->link20, 0, -2);
    }
    buffer += size;
    GAME->records1DD8 = ARCHIVE_DATA(2);
    for (record60 = GAME->records1DD8; record60 < GAME->records1DD8 + 16; record60++) {
        fn_800EA618(record60->link28, 0, -2);
    }
    GAME->records1DDC = ARCHIVE_DATA(3);
    for (record60 = GAME->records1DDC; record60 < GAME->records1DDC + 64; record60++) {
        fn_800EA618(record60->link28, 0, -2);
    }
    GAME->records1DE0 = ARCHIVE_DATA(4);
    for (record60 = GAME->records1DE0; record60 < GAME->records1DE0 + 16; record60++) {
        fn_800EA618(record60->link28, 0, -2);
    }
    GAME->dataC74 = ARCHIVE_DATA(5);
    GAME->dataC80 = ARCHIVE_DATA(6);
    GAME->data1EF4 = ARCHIVE_DATA(7);
    GAME->data1E2C = ARCHIVE_DATA(8);
    GAME->data1E30 = ARCHIVE_DATA(12);
    GAME->value1DD4 = fn_800DF83C(GAME->data1E2C, 0, -2);
    list = ARCHIVE_DATA(9);
    table = ARCHIVE_DATA(10);
    models = ARCHIVE_DATA(11);
    size += fn_8011BCA8(list, models, table, buffer);
    fn_800E2DF8(8, size);
}
