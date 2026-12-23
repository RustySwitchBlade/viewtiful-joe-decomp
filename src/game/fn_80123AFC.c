#include "game.h"

typedef struct Track {
    u16 flags;
    u8 pad2[0x327C - 2];
} Track;

void OSReport();
extern Track lbl_802DE2F4[4];

/* Returns the first track that is not active, or NULL with a message if all are. */
Track *fn_80123AFC(void)
{
    s32 i;
    Track *track;

    for (i = 0; i < 4; i++) {
        track = &lbl_802DE2F4[i];
        if (track->flags == 0) {
            return track;
        }
    }
    OSReport("Snd_seq_work is full.\n");
    return NULL;
}
