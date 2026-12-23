#include "game.h"

typedef struct Track {
    u16 flags;
    u8 pad2[2];
    u32 owner;
    u8 pad8[0x327C - 8];
} Track;

extern Track lbl_802DE2F4[4];

/* Returns the active track with this owner value, or NULL if there is none. */
Track *fn_80123764(u32 owner)
{
    s32 i;
    Track *track;

    if (owner == 0) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        track = &lbl_802DE2F4[i];
        if (track->flags != 0 && track->owner == owner) {
            return track;
        }
    }
    return NULL;
}
