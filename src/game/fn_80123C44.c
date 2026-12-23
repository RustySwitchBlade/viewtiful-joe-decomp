#include "game.h"

typedef struct StreamHeader {
    u8 pad0[0x1C];
    u32 value1C;
} StreamHeader;

typedef struct StreamParams {
    s16 id;
    u8 pad2[0xE];
} StreamParams;

typedef struct Group {
    u32 unk0;
    StreamParams *items;
    u8 *headers;
    u32 unkC;
} Group;

extern Group lbl_802DE2B4[];
StreamParams *fn_80126AA0(s32 group, s32 index);
u32 fn_80123CA8(StreamHeader *header, StreamParams *params, u32 value, const char *filename);

/* Starts the stream described by an entry of a group, reading from the given file; returns the stream's handle. */
u32 fn_80123C44(s32 group, u16 index, const char *filename)
{
    StreamParams *params = fn_80126AA0(group, index);
    u8 *headers = lbl_802DE2B4[group].headers;
    StreamHeader *header = (StreamHeader *)(headers + ((u32 *)headers)[params->id]);

    return fn_80123CA8(header, params, header->value1C, filename);
}
