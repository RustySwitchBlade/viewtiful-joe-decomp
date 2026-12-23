#include "game.h"

typedef struct Stream {
    u8 pad0[0x96];
    u8 value96;
    u8 pad97[2];
    s8 value99;
    u8 value9A;
    s8 value9B;
    u8 pad9C;
    u8 value9D;
    u8 pad9E[0x32];
    u8 file[0x3C];
    u8 requests[2][0x20];
} Stream;

extern Stream lbl_802EACE4[4];

/* Read callback: finds the stream that owns the file and advances its buffer index unless the read failed. */
void fn_80124C60(s32 result, void *file)
{
    Stream *stream = NULL;
    s32 i;

    for (i = 0; i < 4; i++) {
        stream = &lbl_802EACE4[i];
        if (stream->file == file) {
            break;
        }
    }
    stream->value96 = 0;
    switch (result) {
    case -1:
    case -2:
    case -3:
        return;
    }
    stream->value9A = stream->value99;
    if (++stream->value99 == stream->value9B) {
        stream->value99 = 0;
    }
    stream->value9D++;
}
