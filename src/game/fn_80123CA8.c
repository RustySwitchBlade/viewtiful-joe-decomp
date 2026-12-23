#include "game.h"

typedef struct StreamHeader {
    u32 flags;
    u8 pad4[4];
    u32 length;
    u32 rate;
    u8 pad10[4];
    u32 value14;
    u32 value18;
} StreamHeader;

typedef struct StreamParams {
    u8 pad0[2];
    s8 channel;
    u8 pad3[2];
    u8 pan;
    u8 pad6[2];
    u8 auxA;
    u8 auxB;
    s8 slot;
    u8 padB;
    u16 flags;
} StreamParams;

typedef struct Stream {
    u16 active;
    u8 pad2[2];
    u32 handle;
    u8 group;
    u8 kind;
    u8 valueA;
    u8 state;
    StreamHeader *header;
    StreamParams *params;
    u8 *buffer;
    u32 status;
    u32 flags;
    u32 value20;
    u8 error;
    u8 value25;
    u8 value26;
    u8 value27;
    u8 pan;
    u8 value29;
    u8 volume;
    u8 value2B;
    u8 auxA;
    u8 auxB;
    f32 rate;
    u8 pad34[0xE];
    u16 value42[9];
    u32 value54;
    u32 value58;
    u32 length;
    u32 aramBlock;
    u32 blockSize;
    u32 readBlock;
    u8 pad6C[0x10];
    u32 position;
    u32 lastPosition;
    u32 value84;
    u32 value88;
    u32 value8C;
    s16 block;
    s16 lastBlock;
    s16 value94;
    u8 value96;
    u8 value97;
    s8 value98;
    u8 value99;
    s8 value9A;
    u8 value9B;
    u8 value9C;
    u8 value9D;
    s8 value9E;
    s8 value9F;
    s8 blockCount;
    u8 padA1[0x2F];
    u8 file[0x3C];
    u8 requests[2][0x20];
} Stream;

typedef struct StreamGlobals {
    u8 pad0[8];
    u32 handle;
} StreamGlobals;

extern Stream lbl_802EACE4[4];
extern StreamGlobals lbl_802D95C0;
extern u8 lbl_802EB220[4][0x8000];
s32 DVDOpen(const char *filename, void *file);
s32 fn_80123F70(StreamParams *);
s8 fn_80123F8C(StreamParams *);
s32 fn_80125254(Stream *stream, s8 channel);

/* Opens a stream's file and sets up its slot; returns the stream's handle, or 0 if it can't start. */
u32 fn_80123CA8(StreamHeader *header, StreamParams *params, u32 value, const char *filename)
{
    StreamGlobals *globals = &lbl_802D95C0;
    Stream *stream = &lbl_802EACE4[params->slot];

    if (stream->active == 0) {
        DVDOpen(filename, stream->file);
        if (++globals->handle == 0) {
            globals->handle = 1;
        }
        stream->handle = globals->handle;
        if (params->flags & 1) {
            stream->group = 1;
        } else {
            stream->group = 2;
        }
        stream->state = 0;
        stream->header = header;
        stream->params = params;
        stream->buffer = lbl_802EB220[params->slot];
        stream->status = 0;
        stream->flags = header->flags;
        stream->value20 = 0;
        stream->error = 0;
        stream->value25 = 0;
        stream->value26 = 0;
        stream->value27 = 0;
        stream->pan = params->pan;
        stream->value29 = fn_80123F70(params);
        stream->volume = fn_80123F8C(params);
        stream->value2B = 0;
        stream->auxA = params->auxA;
        stream->auxB = params->auxB;
        stream->rate = header->rate;
        stream->value42[0] = 0;
        stream->value42[1] = 0;
        stream->value42[2] = 0;
        stream->value42[3] = 0;
        stream->value42[4] = 0;
        stream->value42[5] = 0;
        stream->value42[6] = 0;
        stream->value42[7] = 0;
        stream->value42[8] = 0;
        stream->value54 = value;
        stream->value58 = 0;
        if (stream->flags & 1) {
            stream->aramBlock = 0x2000;
            stream->readBlock = 0x4000;
            stream->length = header->length & ~1;
        } else {
            stream->aramBlock = 0x4000;
            stream->readBlock = 0x4000;
            stream->length = header->length >> 1;
        }
        if (stream->length != stream->length / stream->readBlock * stream->readBlock) {
            stream->length = (stream->length / stream->readBlock + 1) * stream->readBlock;
        }
        stream->blockSize = stream->aramBlock * 2;
        stream->position = 0;
        stream->lastPosition = 0;
        stream->value84 = stream->blockSize;
        stream->value88 = header->value14;
        stream->value8C = header->value18;
        stream->block = -1;
        stream->lastBlock = -1;
        stream->value94 = -1;
        stream->value96 = 0;
        stream->value97 = 0;
        stream->value98 = 1;
        stream->value99 = 0;
        stream->value9A = -1;
        stream->value9B = 2;
        stream->value9C = 0;
        stream->value9D = 0;
        stream->value9E = 0;
        stream->value9F = -1;
        stream->blockCount = 4;
        if (stream->length <= stream->readBlock * 4) {
            stream->value27 |= 1;
            if (stream->flags & 4) {
                stream->value27 |= 2;
            } else {
                stream->value27 |= 4;
            }
        }
        if (fn_80125254(stream, params->channel) != 1) {
            stream->kind = 0;
            stream->valueA = 0;
            stream->active = 1;
            return stream->handle;
        }
    }
    return 0;
}
