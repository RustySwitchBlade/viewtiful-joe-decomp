/* The Dolphin SDK's SEQ library, a MIDI file player on top of SYN (Mar 2003 build). Names
   follow the public SDK reconstruction doldecomp/dolsdk2004. */
#ifndef DOLPHIN_SEQ_H
#define DOLPHIN_SEQ_H

#include "dolphin/syn.h"

typedef struct _SEQTRACK {
    /* 0x00 */ void* sequence;
    /* 0x04 */ u8* start;
    /* 0x08 */ u8* end;
    /* 0x0C */ u8* current;
    /* 0x10 */ u8 status;
    /* 0x14 */ f32 beatsPerSec;
    /* 0x18 */ u32 defaultTicksPerFrame;
    /* 0x1C */ u32 ticksPerFrame;
    /* 0x20 */ u32 delay;
    /* 0x24 */ u32 state;
} SEQTRACK;

typedef struct _SEQSEQUENCE {
    /* 0x0000 */ void* next;
    /* 0x0004 */ u32 state;
    /* 0x0008 */ u16 nTracks;
    /* 0x000A */ s16 timeFormat;
    /* 0x000C */ u32 tracksRunning;
    /* 0x0010 */ u32 end;
    /* 0x0014 */ SYNSYNTH synth;
    /* 0x3154 */ void (*callback[128])(void*, u8);
    /* 0x3354 */ SEQTRACK track[64];
} SEQSEQUENCE;

#define SEQ_ALL_TRACKS 0xFFFFFFFF

void SEQInit(void);
void SEQRunAudioFrame(void);
void SEQSetState(SEQSEQUENCE* sequence, u32 state);

#endif
