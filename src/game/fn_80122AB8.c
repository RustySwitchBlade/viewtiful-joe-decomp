#include "game.h"

typedef struct Track {
    u16 flags;
    u8 pad2[0x327C - 2];
} Track;

typedef struct Sequencer {
    u8 pad0[0x20];
    u16 flags;
    u8 pad22[0x4C - 0x22];
    u32 time;
    u32 ticks;
} Sequencer;

void fn_80122B7C(Sequencer *, Track *);
extern Sequencer lbl_802D95C0;
extern Track lbl_802DE2F4[4];

/* Adds 4995 to the time, puts the whole thousands it passed in `ticks`, and updates every track with flag 0x10. */
void fn_80122AB8(void)
{
    Sequencer *seq = &lbl_802D95C0;
    u32 previous;
    u32 i;
    Track *track;

    if (seq->flags & 1) {
        seq->flags |= 0x40;
    }
    previous = seq->time;
    seq->time = previous + 4995;
    seq->ticks = seq->time / 1000 - previous / 1000;
    if (seq->time == 999000) {
        seq->time = 0;
    }
    for (i = 0; i < 4; i++) {
        track = &lbl_802DE2F4[i];
        if (track->flags & 0x10) {
            fn_80122B7C(seq, track);
        }
    }
}
