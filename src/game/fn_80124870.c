#include "game.h"

typedef struct Stream {
    u16 flags;
    u8 pad2[0x44];
    s16 volume;
    u8 pad48[4];
    s16 step4C;
    s16 target4E;
    s16 step50;
    s16 target52;
} Stream;

void fn_801248F8(Stream *stream, s32 step, s16 target);
void fn_801249BC(Stream *stream);

/* Advances whichever of the two volume ramps is active; returns 1 if it ended at zero and fn_801249BC was called. */
s32 fn_80124870(Stream *stream)
{
    if (stream->flags & 0x200) {
        if (stream->volume == stream->target52) {
            stream->flags &= ~0x200;
            if (stream->target52 == 0) {
                fn_801249BC(stream);
                return 1;
            }
        } else {
            fn_801248F8(stream, stream->step50, stream->target52);
        }
        return 0;
    }
    if (stream->flags & 0x100) {
        if (stream->volume == stream->target4E) {
            stream->flags &= ~0x100;
            if (stream->target4E == 0) {
                fn_801249BC(stream);
                return 1;
            }
        } else {
            fn_801248F8(stream, stream->step4C, stream->target4E);
        }
    }
    return 0;
}
