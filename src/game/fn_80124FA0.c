#include "game.h"

typedef struct AdpcmLoop {
    u16 predScale;
    u16 yn1;
    u16 yn2;
} AdpcmLoop;

typedef struct StreamHeader {
    u8 pad0[0x70];
    u16 predScale[2];
    u16 yn1[2];
    u16 yn2[2];
} StreamHeader;

typedef struct Stream {
    u8 pad0[0xC];
    StreamHeader *header;
    u8 pad10[0xC];
    u32 flags;
    u8 pad20[6];
    u8 reload;
    u8 pad27[0x3D];
    u32 blockSize;
    u8 pad68[0xC];
    u32 base[2];
    u8 pad7C[0xC];
    u32 position;
    u8 pad8C[4];
    s16 block;
    u8 pad92[0xE];
    s8 blockCount;
    u8 padA1[0xB];
    u32 loop[2];
    u32 end[2];
    u8 padBC[0xC];
    void *voice[2];
} Stream;

void AXSetVoiceAdpcmLoop(void *voice, AdpcmLoop *loop);
void AXSetVoiceType(void *voice, u16 type);
void AXSetVoiceLoopAddr(void *voice, u32 addr);
void AXSetVoiceEndAddr(void *voice, u32 addr);

void fn_80124FA0(Stream *stream)
{
    StreamHeader *header;
    AdpcmLoop loop;
    s32 block;
    u32 offset;

    header = stream->header;
    stream->reload = 1;
    block = (s16)(stream->block + 1);
    if (block == stream->blockCount) {
        block = 0;
    }
    offset = block * stream->blockSize + stream->position % stream->blockSize;
    stream->loop[0] = stream->base[0] + offset;
    stream->loop[1] = stream->base[1] + offset;
    loop.predScale = header->predScale[0];
    loop.yn1 = header->yn1[0];
    loop.yn2 = header->yn2[0];
    AXSetVoiceAdpcmLoop(stream->voice[0], &loop);
    AXSetVoiceType(stream->voice[0], 0);
    AXSetVoiceLoopAddr(stream->voice[0], stream->loop[0]);
    AXSetVoiceEndAddr(stream->voice[0], stream->end[0]);
    if (!(stream->flags & 2)) {
        loop.predScale = header->predScale[1];
        loop.yn1 = header->yn1[1];
        loop.yn2 = header->yn2[1];
        AXSetVoiceAdpcmLoop(stream->voice[1], &loop);
        AXSetVoiceType(stream->voice[1], 0);
        AXSetVoiceLoopAddr(stream->voice[1], stream->loop[1]);
        AXSetVoiceEndAddr(stream->voice[1], stream->end[1]);
    }
}
