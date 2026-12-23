#include "game.h"

typedef struct StreamGlobals {
    u8 pad0[0x14];
    s32 error;
} StreamGlobals;

typedef struct Stream {
    u16 flags;
    u8 pad2[0x16];
    u32 status;
    u8 pad1C[8];
    u8 error;
    u8 pad25[0x73];
    s8 retries;
    u8 pad99[0x37];
    u8 block[0x30];
} Stream;

extern StreamGlobals lbl_802D95C0[];
s32 DVDGetCommandBlockStatus(void *block);

void fn_80125BD4(Stream *stream)
{
    StreamGlobals *globals = lbl_802D95C0;

    stream->error = 0;
    stream->status = DVDGetCommandBlockStatus(stream->block);
    switch (stream->status) {
    case -1:
        stream->error |= 1;
        break;
    case 4:
    case 5:
    case 6:
    case 11:
        stream->error |= 2;
        break;
    }
    if (stream->retries > 2) {
        stream->error |= 4;
    }
    if (stream->error != 0) {
        stream->flags |= 0x8000;
        if (globals->error != -1) {
            switch (stream->status) {
            case 4:
            case 5:
            case 6:
            case 11:
            case -1:
                globals->error = stream->status;
                break;
            }
        }
    }
}
