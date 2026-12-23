#include "movie.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct MovieChunkHeader {
    u16 type;
    u16 frame;
    u32 size;
} MovieChunkHeader;

int fn_800E8AF4(MovieReader *reader, void *destination, u32 length);

s32 fn_800E7E6C(MovieHandle *handle)
{
    MovieChunkHeader header;
    MovieReader *reader = handle->decoder;
    void *videoInfo = (u8 *)handle + 0x74;
    void *audioInfo = (u8 *)handle + 0xC0;
    u32 size;

    if (!fn_800E8AF4(reader, &header, 8)) {
        return 0;
    }
    if (header.type == 1) {
        size = header.size - 4;
        AT(MovieChunkHeader, handle, 0x6C) = header;
        if (!fn_800E8AF4(reader, videoInfo, 4)) {
            return 0;
        }
        if (!fn_800E8AF4(reader, handle->buffer88, size)) {
            return 0;
        }
    } else {
        size = header.size - 4;
        AT(MovieChunkHeader, handle, 0xB8) = header;
        if (!fn_800E8AF4(reader, audioInfo, 4)) {
            return 0;
        }
        if (!fn_800E8AF4(reader, handle->bufferF4, size)) {
            return 0;
        }
    }
    return 1;
}
