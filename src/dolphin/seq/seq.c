/* The Dolphin SDK's SEQ library, seq.c: plays standard MIDI files through SYN. Only what
   the game's binary contains is here: five functions and the helpers inlined into them.
   The library's other functions (adding and removing sequences, tempo, volume) were dropped
   by the original linker and cannot be checked against anything, so they are left out. */
#include "dolphin/seq.h"
#include "dolphin/os/OS.h"

static u8 __SEQMidiEventLength[128] = {
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static SEQSEQUENCE* __SEQSequenceList;

static u32 __SEQGetIntTrack(SEQTRACK* track) {
    u32 value;

    for (value = *track->current & 0x7F; *track->current & 0x80; value = (value << 7) + (*track->current & 0x7F)) {
        track->current++;
    }
    track->current++;
    return value;
}

static void __SEQHandleSysExEvent(SEQTRACK* track) {
    u32 length;

    length = __SEQGetIntTrack(track);
    track->current += length;
}

static void __SEQSetTicksPerFrame(SEQTRACK* track, f32 bps) {
    SEQSEQUENCE* sequence;

    sequence = track->sequence;
    track->beatsPerSec = bps;
    track->ticksPerFrame = 65536.0f * (160.0f / ((32000.0f / bps) / sequence->timeFormat));
}

static void __SEQTempoMetaEvent(SEQTRACK* track) {
    u32 data;
    f32 beatsPerSec;

    data = *track->current;
    track->current++;
    data = (data << 8) + *track->current;
    track->current++;
    data = (data << 8) + *track->current;
    track->current++;
    beatsPerSec = 1000000 / (f32)data;
    __SEQSetTicksPerFrame(track, beatsPerSec);
}

static void __SEQTrackEnd(SEQTRACK* track) {
    SEQSEQUENCE* sequence;

    sequence = track->sequence;
    sequence->tracksRunning--;
    track->state = 0;
    if (sequence->tracksRunning == 0) {
        sequence->end = 1;
    }
}

static void __SEQHandleMetaEvent(SEQTRACK* track) {
    u8 type;
    u32 length;

    type = *track->current;
    track->current++;
    switch (type) {
    case 0x2F:
        __SEQTrackEnd(track);
        return;
    case 0x51:
        length = __SEQGetIntTrack(track);
        __SEQTempoMetaEvent(track);
        return;
    default:
        length = __SEQGetIntTrack(track);
        track->current += length;
        return;
    }
}

static void __SEQHandleSynthEvent(SYNSYNTH* synth, SEQTRACK* track) {
    u8 ch[3];
    u32 bytes;
    void (*callback)(void*, u8);

    bytes = __SEQMidiEventLength[track->status - 0x80];
    ch[0] = track->status;
    switch (bytes) {
    case 0:
        break;
    case 1:
        ch[1] = *track->current;
        track->current++;
        break;
    case 2:
        ch[1] = *track->current;
        track->current++;
        ch[2] = *track->current;
        track->current++;
        break;
    }
    if ((ch[0] & 0xF0) == 0xB0) {
        callback = ((SEQSEQUENCE*)track->sequence)->callback[ch[1]];
        if (callback) {
            callback(track, ch[1]);
        }
    }
    SYNMidiInput(synth, ch);
}

static void __SEQRunEvent(SYNSYNTH* synth, SEQTRACK* track) {
    u8 event;

    /* The debug library checks its arguments here. In this build the checks compile to
       nothing, but with nothing here at all the compiler inlines this function into
       SEQRunAudioFrame, and in the original it does not. A dead call reproduces that, as in
       synctrl.c's __SYNSetData. What the original's macro expanded to is not known. */
    if (0) {
        OSReport(NULL);
    }
    event = *track->current;
    if (event >= 0x80) {
        track->status = event;
        track->current++;
    }
    switch (track->status) {
    case 0xF7:
    case 0xF0:
        __SEQHandleSysExEvent(track);
        break;
    case 0xFF:
        __SEQHandleMetaEvent(track);
        break;
    default:
        __SEQHandleSynthEvent(synth, track);
        break;
    }
    if (track->current >= track->end) {
        __SEQTrackEnd(track);
    }
}

void SEQInit(void) {
    __SEQSequenceList = NULL;
}

void SEQRunAudioFrame(void) {
    SEQSEQUENCE* sequence;
    u32 i;
    SEQTRACK* track;
    u32 ticks;

    for (sequence = __SEQSequenceList; sequence != NULL; sequence = sequence->next) {
        if (sequence->state == 1 || sequence->state == 2) {
            for (i = 0; i < sequence->nTracks; i++) {
                track = &sequence->track[i];
                if (track->state == 1 || track->state == 2) {
                    ticks = track->ticksPerFrame;
                    if (track->delay > ticks) {
                        track->delay -= ticks;
                    } else {
                        while (ticks >= track->delay) {
                            ticks -= track->delay;
                            __SEQRunEvent(&sequence->synth, track);
                            if (track->state != 0) {
                                track->delay = __SEQGetIntTrack(track) << 16;
                            } else {
                                break;
                            }
                        }
                        track->delay -= ticks;
                    }
                }
            }
        }
        if (sequence->end) {
            if (sequence->state == 2) {
                SEQSetState(sequence, 0);
                SEQSetState(sequence, 2);
            } else {
                SEQSetState(sequence, 0);
            }
        }
    }
}

void SEQSetState(SEQSEQUENCE* sequence, u32 state) {
    int i;

    switch (state) {
    case 1:
    case 2:
        if (sequence->state == 0) {
            BOOL old;

            old = OSDisableInterrupts();
            for (i = 0; i < sequence->nTracks; i++) {
                SEQTRACK* track = &sequence->track[i];

                track->current = track->start;
                track->ticksPerFrame = track->defaultTicksPerFrame;
                track->delay = __SEQGetIntTrack(track) << 16;
                track->state = 1;
            }
            sequence->tracksRunning = sequence->nTracks;
            OSRestoreInterrupts(old);
        }
        sequence->end = 0;
        break;
    case 0:
    case 3: {
        BOOL old;
        u8 ch[3];

        for (i = 0; i < 16; i++) {
            old = OSDisableInterrupts();
            ch[0] = i | 0xB0;
            ch[1] = 0x7B;
            ch[2] = 0;
            SYNMidiInput(&sequence->synth, ch);
            OSRestoreInterrupts(old);
        }
        break;
    }
    }
    sequence->state = state;
}

/* Two constants of functions the linker dropped, __SEQInitTracks and SEQSetTempo, are still
   in the original's .sdata2 (0x80339A58..0x80339A60). Kept by hand so the section is whole. */
#pragma push
#pragma force_active on
const f32 __seq_16000 = 16000.0f;
const f32 __seq_60 = 60.0f;
#pragma pop
