#include "movie.h"
#include "hvqm4_audio.h"

/* The audio side of MovieHandle. */
typedef struct MovieAudio {
    MovieReader *reader;
    u32 state;
    u32 flags;
    u8 padC[0x28 - 0xC];
    s32 frameCount;
    u8 pad2C[0x48 - 0x2C];
    u8 format;
    u8 pad49[0x68 - 0x49];
    u16 frame;
    u8 pad6A[0xBA - 0x6A];
    u16 mode;
    u8 padBC[0xC0 - 0xBC];
    u32 sampleCount;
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
    MovieAudioChunk chunks[3]; /* 0x118 */
} MovieAudio;

void *memcpy();
s32 fn_8012272C(void);

/* Decodes one audio frame and appends it to the ring as a chunk of whole 32-byte lines. The remainder is carried into
   the next chunk; the last frame's chunk is padded with zeros instead. When fn_8012272C returns 0, both channels get
   their average. */
int fn_800E80D8(MovieAudio *handle) {
    s16 *samples;
    MovieAudioChunk *chunk;
    u32 size;
    u8 *data;

    if (!(handle->flags & 4)) {
        samples = handle->samples;
        fn_801F5128(handle->source, samples, handle->format, handle->mode, handle->sampleCount, &handle->decoder);
        size = (u8 *)handle->decoder.output - (u8 *)samples;
        if (handle->write + ((size + 31) & ~31) > handle->ring + handle->ringSize) {
            if (handle->carrySize != 0) {
                memcpy(handle->ring, handle->carry, handle->carrySize);
                handle->carry = handle->ring;
                handle->write = handle->carry + handle->carrySize;
            } else {
                handle->write = handle->ring;
            }
        }
        memcpy(handle->write, samples, size);
        if (handle->frame != handle->frameCount - 1) {
            chunk = &handle->chunks[(u16)(handle->frame % 3)];
            chunk->length = (size + handle->carrySize) & ~31;
            chunk->frame = handle->frame;
            chunk->buffer = handle->carrySize != 0 ? handle->carry : handle->write;
            handle->write += size;
            handle->carry = (u8 *)chunk->buffer + chunk->length;
            handle->carrySize = handle->write - handle->carry;
        } else {
            chunk = &handle->chunks[(u16)(handle->frame % 3)];
            chunk->length = (size + handle->carrySize + 31) & ~31;
            chunk->frame = handle->frame;
            chunk->buffer = handle->carrySize != 0 ? handle->carry : handle->write;
            data = (u8 *)chunk->buffer + size + handle->carrySize;
            do {
                *data++ = 0;
                size++;
            } while ((size + handle->carrySize) & 31);
        }
        if (fn_8012272C() == 0) {
            data = chunk->buffer;
            for (size = chunk->length; size != 0; size -= 4) {
                ((s16 *)data)[1] = ((s16 *)data)[0] = (((s16 *)data)[0] + ((s16 *)data)[1]) >> 1;
                data += 4;
            }
        }
    }
    return 1;
}
