#include "game.h"

typedef struct Track {
    u8 pad0[0xA];
    u16 state;
    u32 valueC;
    u16 value10;
    u8 pad12[2];
    u16 value14;
    u16 volume;
    u8 pad18[4];
    u16 value1C;
    u16 value1E;
    u16 value20;
    u16 value22;
    u8 pad24[0x317C - 0x24];
    u32 value317C;
    u32 value3180;
    u32 delta;
    u8 status;
    u8 pad3189[0x319A - 0x3189];
    u8 flags319A[16];
    s8 value31AA[16];
    s8 value31BA[16];
    s8 value31CA[16];
    s8 value31DA[16];
    s8 value31EA[16];
    s8 value31FA[16];
    s8 value320A[16];
    s8 value321A[16];
    s8 value322A[16];
    s8 value323A[16];
    s8 value324A[16];
    s8 value325A[16];
    s8 value326A[16];
} Track;

/* Resets a track's counters and the controller, program and pitch bend values recorded for its 16 channels. */
void fn_80123B60(Track *track)
{
    s32 i;

    track->state = 0;
    track->valueC = 0;
    track->value10 = 0;
    track->value14 = 0;
    track->volume = 0;
    track->value1C = 0;
    track->value1E = 0;
    track->value20 = 0;
    track->value22 = 0;
    track->value317C = 1000;
    track->value3180 = 480;
    track->delta = 0;
    track->status = 0;
    for (i = 0; i < 16; i++) {
        track->flags319A[i] = 0;
        track->value31AA[i] = 0;
        track->value31BA[i] = -1;
        track->value31CA[i] = 0;
        track->value31DA[i] = 0;
        track->value31EA[i] = -1;
        track->value31FA[i] = 0;
        track->value320A[i] = 0;
        track->value321A[i] = -1;
        track->value322A[i] = -1;
        track->value323A[i] = 0;
        track->value324A[i] = 0;
        track->value325A[i] = 0;
        track->value326A[i] = 0;
    }
}
