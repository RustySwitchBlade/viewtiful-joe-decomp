#include "game.h"

/* The thirteen arrays at the start of the game state, followed by their
 * entry counts and their sizes in bytes. Only the entry sizes matter here. */
typedef struct Entry0 { u8 bytes[0xFA8]; } Entry0;
typedef struct Entry4 { u8 bytes[0x1270]; } Entry4;
typedef struct Entry8 { u8 bytes[0xA88]; } Entry8;
typedef struct EntryC { u8 bytes[0x7C8]; } EntryC;
typedef struct Entry10 { u8 bytes[0x388]; } Entry10;
typedef struct Entry14 { u8 bytes[0x74]; } Entry14;
typedef struct Entry18 { u8 bytes[0x2C]; } Entry18;
typedef struct Entry1C { u8 bytes[0x54]; } Entry1C;
typedef struct Entry20 { u8 bytes[0x208]; } Entry20;
typedef struct Entry24 { u8 bytes[0x14C]; } Entry24;
typedef struct Entry28 { u8 bytes[0x44]; } Entry28;
typedef struct Entry2C { u8 bytes[0x18]; } Entry2C;
typedef struct Entry30 { u8 bytes[0x120]; } Entry30;

typedef struct GameArrays {
    Entry0 *entries0; /* 0x00 */
    Entry4 *entries4; /* 0x04 */
    Entry8 *entries8; /* 0x08 */
    EntryC *entriesC; /* 0x0C */
    Entry10 *entries10; /* 0x10 */
    Entry14 *entries14; /* 0x14 */
    Entry18 *entries18; /* 0x18 */
    Entry1C *entries1C; /* 0x1C */
    Entry20 *entries20; /* 0x20 */
    Entry24 *entries24; /* 0x24 */
    Entry28 *entries28; /* 0x28 */
    Entry2C *entries2C; /* 0x2C */
    Entry30 *entries30; /* 0x30 */
    s32 count0; /* 0x34 */
    s32 count4; /* 0x38 */
    s32 count8; /* 0x3C */
    s32 countC; /* 0x40 */
    s32 count10; /* 0x44 */
    s32 count14; /* 0x48 */
    s32 count18; /* 0x4C */
    s32 count1C; /* 0x50 */
    s32 count20; /* 0x54 */
    s32 count24; /* 0x58 */
    s32 count28; /* 0x5C */
    s32 count2C; /* 0x60 */
    s32 count30; /* 0x64 */
    s32 size0; /* 0x68 */
    s32 size4; /* 0x6C */
    s32 size8; /* 0x70 */
    s32 sizeC; /* 0x74 */
    s32 size10; /* 0x78 */
    s32 size14; /* 0x7C */
    s32 size18; /* 0x80 */
    s32 size1C; /* 0x84 */
    s32 size20; /* 0x88 */
    s32 size24; /* 0x8C */
    s32 size28; /* 0x90 */
    s32 size2C; /* 0x94 */
    s32 size30; /* 0x98 */
    void *buffer9C; /* 0x9C */
    void *bufferA0; /* 0xA0 */
} GameArrays;

#define GAME ((GameArrays *)lbl_803381B0)
#define ALIGN32(x) (((x) + 0x1F) & ~0x1F)

void *fn_800E1A78(s32 size, const char *name);

/* Sets the length of the thirteen arrays and allocates them, then two more
 * buffers. */
void fn_800DA094(void)
{
    GAME->count0 = 4;
    GAME->count4 = 0x38;
    GAME->count8 = 0x38;
    GAME->countC = 0x1E0;
    GAME->count10 = 0x140;
    GAME->count14 = 0x40;
    GAME->count18 = 1;
    GAME->count1C = 0x38;
    GAME->count20 = 0x20;
    GAME->count24 = 0x348;
    GAME->count28 = 0x348;
    GAME->count2C = 0x80;
    GAME->count30 = 0x10;

    GAME->size0 = ALIGN32(GAME->count0 * sizeof(Entry0));
    GAME->size4 = ALIGN32(GAME->count4 * sizeof(Entry4));
    GAME->size8 = ALIGN32(GAME->count8 * sizeof(Entry8));
    GAME->sizeC = ALIGN32(GAME->countC * sizeof(EntryC));
    GAME->size10 = ALIGN32(GAME->count10 * sizeof(Entry10));
    GAME->size14 = ALIGN32(GAME->count14 * sizeof(Entry14));
    GAME->size18 = ALIGN32(GAME->count18 * sizeof(Entry18));
    GAME->size1C = ALIGN32(GAME->count1C * sizeof(Entry1C));
    GAME->size20 = ALIGN32(GAME->count20 * sizeof(Entry20));
    GAME->size24 = ALIGN32(GAME->count24 * sizeof(Entry24));
    GAME->size28 = ALIGN32(GAME->count28 * sizeof(Entry28));
    GAME->size2C = ALIGN32(GAME->count2C * sizeof(Entry2C));
    GAME->size30 = ALIGN32(GAME->count30 * sizeof(Entry30));

    GAME->entries0 = fn_800E1A78(GAME->size0, "MU_WORK");
    GAME->entries4 = fn_800E1A78(GAME->size4, "EM_WORK");
    GAME->entries8 = fn_800E1A78(GAME->size8, "OM_WORK");
    GAME->entriesC = fn_800E1A78(GAME->sizeC, "SCR_WORK");
    GAME->entries10 = fn_800E1A78(GAME->size10, "ESP_WORK");
    GAME->entries14 = fn_800E1A78(GAME->size14, "PRIM_WORK");
    GAME->entries18 = fn_800E1A78(GAME->size18, "LIGHT_WORK");
    GAME->entries1C = fn_800E1A78(GAME->size1C, "COLLISION_WORK");
    GAME->entries20 = fn_800E1A78(GAME->size20, "SCE_WORK");
    GAME->entries24 = fn_800E1A78(GAME->size24, "PARTS_WORK");
    GAME->entries28 = fn_800E1A78(GAME->size28, "MODEL_WORK");
    GAME->entries2C = fn_800E1A78(GAME->size2C, "MEMORY_WORK");
    GAME->entries30 = fn_800E1A78(GAME->size30, "ETASK_WORK");
    GAME->buffer9C = fn_800E1A78(0x4000, "TEXOBJ_SCR");
    GAME->bufferA0 = fn_800E1A78(0x20800, "TEXOBJ_SCR");
}
