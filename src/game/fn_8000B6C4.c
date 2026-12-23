#include "game.h"

/* The record in fn_8000AD18.c; only the fields used here are named. */
typedef struct StreamFile {
    volatile u32 flags;      /* 0x00 */
    u8 pad04[0x48 - 0x04];
    struct StreamFile *next; /* 0x48 */
    u8 pad4C[0x8E - 0x4C];
    u8 slot;                 /* 0x8E */
} StreamFile;

typedef struct {
    u8 pad00[0x04];
    volatile u16 flags;      /* 0x04 */
    u8 pad06[0x10 - 0x06];
    StreamFile *current;     /* 0x10 */
    StreamFile *queue;       /* 0x14 */
} StreamState;

typedef struct {
    u32 status;
    u32 value4;
    u32 value8;
    u32 valueC;
} StreamSlot;

extern StreamState lbl_80261D80;
extern StreamSlot lbl_802630C0[];

void ARQFlushQueue(void);
s32 DVDCancelAllAsync(void (*callback)());
void fn_8000B6AC(void);

/* Empties the queue, setting each file's slot status to 0x40, waits for the current file's ARAM transfer
   (flag 0x40000000) and cancels all DVD commands. The callback fn_8000B6AC clears bit 0 of the state's flags. */
s32 fn_8000B6C4(void) {
    StreamState *state = &lbl_80261D80;
    StreamFile *file = state->queue;
    StreamFile *current;

    state->queue = 0;
    while (file != 0) {
        file->flags = 0;
        lbl_802630C0[file->slot].status = 0x40;
        file = file->next;
    }
    current = state->current;
    if (current != 0) {
        while (current->flags & 0x40000000) {
        }
        ARQFlushQueue();
        current->flags = 0;
    }
    state->flags |= 1;
    DVDCancelAllAsync(fn_8000B6AC);
    for (;;) {
        if (!(state->flags & 1)) {
            break;
        }
    }
    state->current = 0;
    return 1;
}
