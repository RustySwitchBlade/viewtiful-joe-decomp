#include "game.h"

/* The record in fn_8000AD18.c; only the fields used here are named. */
typedef struct {
    volatile u32 flags;      /* 0x00 */
    u8 pad04[0x8E - 0x04];
    u8 slot;                 /* 0x8E */
    u8 pad8F[0x94 - 0x8F];
} StreamFile;

typedef struct {
    u8 pad00[0x02];
    u8 nextSlot;             /* 0x02 */
} StreamState;

typedef struct {
    u32 status;
    u32 value4;
    u32 value8;
    u32 valueC;
} StreamSlot;

extern StreamFile lbl_80261DC4[32];
extern StreamSlot lbl_802630C0[32];

void *memset();

/* Finds a free file record, clears it, gives it the next slot and clears that too; returns NULL if all
   32 records are in use. */
StreamFile *fn_8000B780(StreamState *state) {
    StreamFile *file;
    s32 i;

    for (i = 0; i < 32; i++) {
        file = &lbl_80261DC4[i];
        if (file->flags == 0) {
            memset(file, 0, sizeof(StreamFile));
            file->flags = 1;
            file->slot = state->nextSlot;
            state->nextSlot = (state->nextSlot + 1) % 32;
            memset(&lbl_802630C0[file->slot], 0, sizeof(StreamSlot));
            return file;
        }
    }
    return 0;
}
