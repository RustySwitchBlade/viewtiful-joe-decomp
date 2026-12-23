#include "game.h"

/* The record in fn_8000AD18.c; only flags and the fields used here are named. */
typedef struct StreamFile {
    volatile u32 flags;      /* 0x00 */
    u8 pad04[0x44 - 0x04];
    struct StreamFile *prev; /* 0x44 */
    struct StreamFile *next; /* 0x48 */
    u8 pad4C[0x8C - 0x4C];
    u16 value8C;             /* 0x8C */
    u8 slot;                 /* 0x8E */
} StreamFile;

typedef struct {
    u8 pad00[0x10];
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

/* Inserts a file into the queue, which is kept in ascending order of value8C, sets its slot's
   status to 1 and returns the slot. */
s32 fn_8000B5AC(StreamFile *file) {
    StreamState *state = &lbl_80261D80;
    StreamFile *other;

    if (state->queue == 0) {
        state->queue = file;
        file->next = 0;
        file->prev = 0;
    } else {
        other = state->queue;
        for (;;) {
            if (file->value8C < other->value8C) {
                file->next = other;
                file->prev = other->prev;
                other->prev = file;
                if (state->queue == other) {
                    state->queue = file;
                } else {
                    file->prev->next = file;
                }
                break;
            }
            if (other->next == 0) {
                other->next = file;
                file->prev = other;
                file->next = 0;
                break;
            }
            other = other->next;
        }
    }
    lbl_802630C0[file->slot].status = 1;
    return file->slot;
}
