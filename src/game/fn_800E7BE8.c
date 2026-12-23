#include "movie.h"
#include "hvqm4_audio.h"

/* The file header, 0x44 bytes read by fn_800E7A64 to MovieHandle + 0xC. */
typedef struct MovieFileHeader {
    u8 pad0[0x30];
    u32 audioChunkSize;
    u8 pad34[0x40 - 0x34];
    u32 sampleRate;
} MovieFileHeader;

/* The audio side of MovieHandle. */
typedef struct MovieAudio {
    MovieReader *reader;
    u32 state;
    u32 flags;
    MovieFileHeader header; /* 0xC */
    u8 pad50[0xC4 - 0x50];
    Hvqm4AudioState decoder; /* 0xC4 */
    u8 padE8[0xEC - 0xE8];
    s16 *ringBegin;
    s16 *ringEnd;
    u8 *source;   /* 0xF4 */
    s16 *samples; /* 0xF8 */
    u8 *ring;     /* 0xFC */
    u8 *write;    /* 0x100 */
    u8 *carry;    /* 0x104 */
    u32 carrySize;
    u32 ringSize; /* 0x10C */
    void *defaultBuffer;
    u32 defaultSize;
} MovieAudio;

void *memset(void *ptr, int value, u32 size);

/* Allocates the audio buffers from the sizes in the file header, or sets flag 4 if its sample rate is 0. */
void fn_800E7BE8(MovieAudio *handle) {
    MovieFileHeader *header = &handle->header;
    u32 size;

    if (header->sampleRate == 0) {
        handle->flags |= 4;
        return;
    }
    handle->source = lbl_803381DC(header->audioChunkSize);
    size = (((header->sampleRate * 4) >> 2) + 31) & ~31;
    handle->ring = lbl_803381DC(size);
    handle->ringSize = size;
    handle->write = handle->ring;
    size = ((header->audioChunkSize * 4 + 31) & ~31) + 32;
    handle->samples = lbl_803381DC(size);
    handle->defaultBuffer = lbl_803381DC(size);
    handle->defaultSize = size;
    memset(handle->defaultBuffer, 0, size);
    handle->decoder.ringBegin = handle->samples;
    handle->decoder.ringEnd = (s16 *)((u8 *)handle->samples + size);
    handle->ringBegin = handle->decoder.ringBegin;
    handle->ringEnd = handle->decoder.ringEnd;
}
