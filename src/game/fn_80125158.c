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
    u16 predScale[2];
    u8 padC0[8];
    void *voice[2];
} Stream;

void AXSetVoiceAdpcmLoop(void *voice, AdpcmLoop *loop);
void AXSetVoiceType(void *voice, u16 type);
void AXSetVoiceLoopAddr(void *voice, u32 addr);
void AXSetVoiceEndAddr(void *voice, u32 addr);

void fn_80125158(Stream *stream)
{
    AdpcmLoop loop;
    u32 length;

    stream->loop[0] = stream->base[0] + 2;
    stream->loop[1] = stream->base[1] + 2;
    length = 0x1FFFF;
    if (stream->flags & 1) {
        length = 0xFFFF;
    }
    stream->end[0] = stream->base[0] + length;
    stream->end[1] = stream->base[1] + length;
    loop.predScale = stream->predScale[0];
    loop.yn1 = 0;
    loop.yn2 = 0;
    AXSetVoiceAdpcmLoop(stream->voice[0], &loop);
    AXSetVoiceType(stream->voice[0], 1);
    AXSetVoiceLoopAddr(stream->voice[0], stream->loop[0]);
    AXSetVoiceEndAddr(stream->voice[0], stream->end[0]);
    if (!(stream->flags & 2)) {
        loop.predScale = stream->predScale[1];
        loop.yn1 = 0;
        loop.yn2 = 0;
        AXSetVoiceAdpcmLoop(stream->voice[1], &loop);
        AXSetVoiceType(stream->voice[1], 1);
        AXSetVoiceLoopAddr(stream->voice[1], stream->loop[1]);
        AXSetVoiceEndAddr(stream->voice[1], stream->end[1]);
    }
}
