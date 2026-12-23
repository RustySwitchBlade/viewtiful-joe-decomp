#include "game.h"

typedef struct Track {
    u16 flags;
    u8 pad2[0x317C - 2];
    s32 tempo;
    s32 step;
    s32 delta;
} Track;

void fn_80122F68(void *, Track *);
u32 fn_80123828(Track *);

/* Takes one step off the track's delay. Each time the delay has run out, runs the next event, reads the delay after it
   and, unless that is 0, takes a step off it too. Returns once some delay is left or flag 0x10 is clear after an event. */
void fn_80122EE0(void *event, Track *track)
{
    while (1) {
        if (track->delta == 0) {
            fn_80122F68(event, track);
            if (!(track->flags & 0x10)) {
                return;
            }
            track->delta = fn_80123828(track) * track->tempo;
            continue;
        }
        track->delta -= track->step;
        if (track->delta > 0) {
            break;
        }
        track->delta = 0;
    }
}
