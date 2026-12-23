#include "game.h"

/* The thirteen arrays at the start of the game state, followed by their
 * entry counts. Only the entry sizes matter here. */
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
} GameArrays;

#define GAME ((GameArrays *)lbl_803381B0)

void fn_8019C444(void *);
void fn_8019C5C0(void *);
void fn_8019C7CC(void *);
void fn_8019C964(void *);
void fn_8019CAC0(void *);
void fn_8019CBF4(void *);
void fn_8019CCCC(void *);
void fn_8019CE70(void *);
void fn_8019CF9C(void *);
void fn_8019C174(void *);
void fn_8019C05C(void *);
void fn_800E3064(void *);
void fn_8019D1D4(void *);

/* Calls the matching per-entry function on every entry of the thirteen arrays. */
void fn_800D9CDC(void)
{
    Entry0 *p0;
    Entry4 *p4;
    Entry8 *p8;
    EntryC *pC;
    Entry10 *p10;
    Entry14 *p14;
    Entry18 *p18;
    Entry1C *p1C;
    Entry20 *p20;
    Entry24 *p24;
    Entry28 *p28;
    Entry2C *p2C;
    Entry30 *p30;

    for (p0 = GAME->entries0; p0 < GAME->entries0 + GAME->count0; p0++) {
        fn_8019C444(p0);
    }

    for (p4 = GAME->entries4; p4 < GAME->entries4 + GAME->count4; p4++) {
        fn_8019C5C0(p4);
    }

    for (p8 = GAME->entries8; p8 < GAME->entries8 + GAME->count8; p8++) {
        fn_8019C7CC(p8);
    }

    for (pC = GAME->entriesC; pC < GAME->entriesC + GAME->countC; pC++) {
        fn_8019C964(pC);
    }

    for (p10 = GAME->entries10; p10 < GAME->entries10 + GAME->count10; p10++) {
        fn_8019CAC0(p10);
    }

    for (p14 = GAME->entries14; p14 < GAME->entries14 + GAME->count14; p14++) {
        fn_8019CBF4(p14);
    }

    for (p18 = GAME->entries18; p18 < GAME->entries18 + GAME->count18; p18++) {
        fn_8019CCCC(p18);
    }

    for (p1C = GAME->entries1C; p1C < GAME->entries1C + GAME->count1C; p1C++) {
        fn_8019CE70(p1C);
    }

    for (p20 = GAME->entries20; p20 < GAME->entries20 + GAME->count20; p20++) {
        fn_8019CF9C(p20);
    }

    for (p24 = GAME->entries24; p24 < GAME->entries24 + GAME->count24; p24++) {
        fn_8019C174(p24);
    }

    for (p28 = GAME->entries28; p28 < GAME->entries28 + GAME->count28; p28++) {
        fn_8019C05C(p28);
    }

    for (p2C = GAME->entries2C; p2C < GAME->entries2C + GAME->count2C; p2C++) {
        fn_800E3064(p2C);
    }

    for (p30 = GAME->entries30; p30 < GAME->entries30 + GAME->count30; p30++) {
        fn_8019D1D4(p30);
    }
}
