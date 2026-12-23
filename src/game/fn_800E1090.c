/* Loads the three pld/ files (.bin, .tpl, .mt2) that index15D picks from lbl_80226650 at heapTop, unless
 * they are loaded already, turns the offsets in the first two into addresses, and adds up a buffer size
 * from the counts of each block in the first and the table entry. Field names describe the accesses only.
 */
#include "types.h"

#define ALIGN32(x) (((x) + 31) & ~31)

typedef struct {
    u8 pad0[0x38];
    u16 count38;
    u16 count3A;
} Block;

/* A list of offsets from its own start. */
typedef struct {
    u32 count;
    u32 offsets[1];
} BlockList;

typedef struct {
    s16 index;
    BlockList *blocks;
    void *textures;
    void *mt2;
    u32 unk10;
    u32 bufferSize;
} FileSet;

typedef struct {
    u8 pad0[8];
    FileSet *set;
} FileSetRef;

typedef struct {
    u8 pad0[0x15D];
    s8 index15D;
    s8 index15E;
    u8 pad15F[0x580 - 0x15F];
    u32 heapTop;
    u32 unk584;
    u8 pad588[0x594 - 0x588];
    u32 unk594, unk598, unk59C, unk5A0;
    FileSetRef ref5A4;
    FileSet sets5B0[8];
} Game;

typedef struct {
    const char *blocks;
    const char *textures;
    const char *mt2;
    u32 unkC, unk10;
    u32 extraSize;
} FileNames;

extern Game *lbl_803381B0;
extern FileNames lbl_80226650[];

void *memset();
void fn_8000BE1C(s32);
u32 fn_8000AC3C(const char *, void *, s32);
void fn_801A4B78(Block *);
void fn_801A4BD8(void *);

void fn_800E1090(void)
{
    FileSetRef *ref;

    if (lbl_803381B0->index15E == lbl_803381B0->index15D && lbl_803381B0->unk59C != 0) {
        return;
    }
    fn_8000BE1C(5);
    lbl_803381B0->unk59C = lbl_803381B0->heapTop;
    lbl_803381B0->unk5A0 = lbl_803381B0->unk584;
    lbl_803381B0->unk594 = 0;
    lbl_803381B0->unk598 = 0;
    if (lbl_803381B0->index15D >= 0) {
        lbl_803381B0->index15E = lbl_803381B0->index15D;
    }
    ref = &lbl_803381B0->ref5A4;
    memset(ref, 0, sizeof(FileSetRef));
    memset(lbl_803381B0->sets5B0, 0, sizeof(lbl_803381B0->sets5B0));
    ref->set = lbl_803381B0->sets5B0;
    lbl_803381B0->sets5B0[0].index = lbl_803381B0->index15D;
    ref->set->blocks = (BlockList *)lbl_803381B0->heapTop;
    lbl_803381B0->heapTop += ALIGN32(fn_8000AC3C(lbl_80226650[lbl_803381B0->index15D].blocks, ref->set->blocks, 0));
    ref->set->textures = (void *)lbl_803381B0->heapTop;
    lbl_803381B0->heapTop += ALIGN32(fn_8000AC3C(lbl_80226650[lbl_803381B0->index15D].textures, ref->set->textures, 0));
    ref->set->mt2 = (void *)lbl_803381B0->heapTop;
    lbl_803381B0->heapTop += ALIGN32(fn_8000AC3C(lbl_80226650[lbl_803381B0->index15D].mt2, ref->set->mt2, 0));
    ref->set->unk10 = 0;
    {
        BlockList *blocks = ref->set->blocks;
        u32 i;

        if (blocks != 0) {
            for (i = 0; i < blocks->count; i++) {
                fn_801A4B78((Block *)(blocks->offsets[i] + (u32)blocks));
            }
        }
    }
    if (ref->set->textures != 0) {
        fn_801A4BD8(ref->set->textures);
    }
    {
        BlockList *blocks = ref->set->blocks;
        u32 i;

        ref->set->bufferSize = 0;
        if (blocks != 0) {
            for (i = 0; i < blocks->count; i++) {
                Block *block = (Block *)(blocks->offsets[i] + (u32)blocks);

                ref->set->bufferSize += ALIGN32(block->count38 * 6);
                ref->set->bufferSize += ALIGN32(block->count38 * 6);
                ref->set->bufferSize += ALIGN32(block->count38 * 2);
                ref->set->bufferSize += ALIGN32(block->count3A * 6);
            }
        }
    }
    ref->set->bufferSize += lbl_80226650[lbl_803381B0->index15D].extraSize;
}
