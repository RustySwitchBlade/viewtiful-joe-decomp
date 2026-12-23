#include "game.h"

typedef struct Stream {
    u16 active;
    u8 pad2[2];
    s32 handle;
    u8 pad8[0x144];
} Stream;

extern Stream lbl_802EACE4[4];

/* Returns the active stream with this handle, or NULL. */
Stream *fn_80125A48(s32 handle)
{
    u32 i;

    if (handle == 0) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        Stream *stream = &lbl_802EACE4[i];

        if (stream->active != 0 && stream->handle == handle) {
            return stream;
        }
    }
    return NULL;
}
