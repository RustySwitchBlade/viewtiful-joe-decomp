#include "game.h"

typedef struct _AXVPB AXVPB;

void MIXReleaseChannel(AXVPB *axvpb);
void AXFreeVoice(AXVPB *axvpb);

typedef struct SndVoice {
    u16 state;
} SndVoice;

typedef struct Stream {
    u16 state0;
    u8 pad2[0x1A];
    u32 flags;
    u8 pad20[0xA0];
    SndVoice *sndVoices[2];
    AXVPB *voices[2];
} Stream;

/* Releases a stream's voices; the second one is used only when flag 2 is clear. */
void fn_80125978(Stream *stream)
{
    SndVoice *sndVoice;

    if (stream->state0 & 0x20) {
        MIXReleaseChannel(stream->voices[0]);
    }
    AXFreeVoice(stream->voices[0]);
    stream->voices[0] = NULL;
    sndVoice = stream->sndVoices[0];
    sndVoice->state = 0;
    if (!(stream->flags & 2)) {
        if (stream->state0 & 0x20) {
            MIXReleaseChannel(stream->voices[1]);
        }
        AXFreeVoice(stream->voices[1]);
        stream->voices[1] = NULL;
        sndVoice = stream->sndVoices[1];
        sndVoice->state = 0;
    }
}
