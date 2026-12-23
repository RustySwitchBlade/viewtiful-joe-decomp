#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Actor1270 {
    u8 pad0[0x90];
    u8 group;
    u8 pad91[3];
    u8 kind;
    u8 pad95[0xA14 - 0x95];
    u32 seen[8];
    u8 padA34[0x1270 - 0xA34];
} Actor1270;

typedef struct Actors {
    u8 pad0[0x4];
    Actor1270 *actors4; /* 0x1270-byte entries, count at 0x38 */
    u8 *actors8; /* 0xA88-byte entries, count at 0x3C */
    u8 padC[0x38 - 0xC];
    u32 count38;
    u32 count3C;
} Actors;

typedef struct KindTable {
    s32 count;
    u8 (*entries)[8];
} KindTable;

extern KindTable *lbl_8022767C[][7];

void fn_800FE8C0(void *, s32, s32);

#define A ((Actors *)lbl_803381B0)

void fn_801125C8(void)
{
    KindTable *table = lbl_8022767C[(s8)AT(u8, lbl_803381B0, 0xC8C)][(s8)AT(u8, lbl_803381B0, 0xC8D)];
    Actor1270 *a;
    s16 i;

    if (table == 0) {
        return;
    }
    for (a = A->actors4; a < A->actors4 + A->count38; a++) {
        for (i = 0; i < table->count; i++) {
            if ((a->seen[i >> 5] & (0x80000000 >> (i & 0x1F))) && ((u8 *)table->entries)[i << 3] == a->kind && a->group == 6) {
                fn_800FE8C0(a, 1, 0);
            }
        }
    }
    AT(u32, lbl_803381B0, 0xA74) &= ~0x01000000;
}
