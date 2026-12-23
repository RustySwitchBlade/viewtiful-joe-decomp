#include "game.h"

typedef struct Stream {
    u16 state0;
    u8 pad2[0x1A];
    u32 flags;
    u8 pad20[7];
    u8 value27;
    u8 pad28[0x34];
    u32 length;
    u8 pad60[8];
    u32 readBlock;
    u8 pad6C[0x2C];
    u8 value98;
    u8 pad99[3];
    u8 value9C;
    u8 pad9D;
    s8 value9E;
    s8 value9F;
    s8 blockCount;
    u8 padA1[0x2F];
    u8 file[0x3C];
    u8 requests[2][0x20];
} Stream;

extern Stream lbl_802EACE4[4];

/* Transfer callback: finds the stream that owns the request and advances its block position. */
void fn_80124CEC(u32 request)
{
    Stream *stream = NULL;
    s32 i;

    for (i = 0; i < 4; i++) {
        stream = &lbl_802EACE4[i];
        if (stream->flags & 1) {
            if ((u32)stream->requests[1] == request) {
                break;
            }
        } else if ((u32)stream->requests[0] == request) {
            break;
        }
    }
    stream->value9C = 0;
    stream->value9F = stream->value9E;
    if (++stream->value9E == stream->blockCount) {
        stream->value9E = 0;
    }
    if (!(stream->state0 & 2)) {
        s8 last;

        if (stream->value27 & 1) {
            last = stream->length / stream->readBlock - 1;
        } else {
            last = stream->blockCount - 1;
        }
        if (stream->value9F == last) {
            stream->state0 = (stream->state0 & ~4) | 2;
        } else {
            stream->value98++;
        }
    }
}
