#include "game.h"

typedef struct Actor1270 {
    u8 pad0[0x90];
    u8 group;
    u8 pad91[3];
    u8 kind;
    u8 pad95[0xA14 - 0x95];
    u32 seen[8];
    u8 padA34[0x1270 - 0xA34];
} Actor1270;

typedef struct KindEntry {
    u8 kind;
    u8 pad1[3];
    s32 value4;
} KindEntry;

typedef struct KindTable {
    s32 count;
    KindEntry *entries;
} KindTable;

/* The words of Game this function touches, by offset. */
typedef struct GameWork {
    u8 pad0[0x4];
    Actor1270 *actors; /* 0x4 */
    u8 pad8[0x38 - 0x8];
    u32 actorCount; /* 0x38 */
    u8 pad3C[0xC8C - 0x3C];
    s8 modeC8C;
    s8 modeC8D;
} GameWork;

#define WORK ((GameWork *)lbl_803381B0)

extern KindTable *lbl_8022767C[][7];

s32 fn_800A42C4(Actor1270 *, s32, s32, s32, s32);
s32 fn_800E348C(Actor1270 *, s32, s32, s32, s32);
void fn_800FE8C0(Actor1270 *, s32, s32);

/* For each actor, goes through the current stage and area's kind table up to the first entry the actor has already had.
   An entry of the actor's kind, unless the actor's group is 0, calls fn_800FE8C0 with 6 and passes value4, unless it is
   -1, to one of two functions; it is then marked in the actor's bits. */
void fn_80112430(void)
{
    KindTable *table = lbl_8022767C[WORK->modeC8C][WORK->modeC8D];
    Actor1270 *actor;
    KindEntry *entry;
    s16 i;

    if (table == NULL) {
        return;
    }
    for (actor = WORK->actors; actor < WORK->actors + WORK->actorCount; actor++) {
        for (i = 0; i < table->count; i++) {
            if (!(actor->seen[i >> 5] & (0x80000000 >> (i & 0x1F)))) {
                entry = &table->entries[i];
                if (entry->kind == actor->kind && actor->group != 0) {
                    fn_800FE8C0(actor, 6, 0);
                    if (entry->value4 != -1) {
                        if (actor->kind == 6 || actor->kind == 0xC || actor->kind == 4 || actor->kind == 7 ||
                            actor->kind == 0xA9) {
                            fn_800A42C4(actor, entry->value4, 0, 1, 0);
                        } else {
                            fn_800E348C(actor, entry->value4, 0, 1, 0);
                        }
                    }
                    actor->seen[i >> 5] |= 0x80000000 >> (i & 0x1F);
                }
            } else {
                break;
            }
        }
    }
}
