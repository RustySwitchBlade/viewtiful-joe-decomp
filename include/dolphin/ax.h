/* The Dolphin SDK's AX voice library (Mar 11 2003 build). Field and function names follow
   the public SDK reconstruction doldecomp/dolsdk2004; the layout is the one this build's code uses. */
#ifndef DOLPHIN_AX_H
#define DOLPHIN_AX_H

#include "dolphin/types.h"

typedef struct _AXPBMIX {
    u16 vL, vDeltaL, vR, vDeltaR;
    u16 vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    u16 vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    u16 vAuxBS, vDeltaAuxBS, vS, vDeltaS;
    u16 vAuxAS, vDeltaAuxAS;
} AXPBMIX;

typedef struct _AXPBITD {
    u16 flag, bufferHi, bufferLo, shiftL, shiftR, targetShiftL, targetShiftR;
} AXPBITD;

typedef struct _AXPBUPDATE {
    u16 updNum[5];
    u16 dataHi, dataLo;
} AXPBUPDATE;

typedef struct _AXPBDPOP {
    s16 aL, aAuxAL, aAuxBL, aR, aAuxAR, aAuxBR, aS, aAuxAS, aAuxBS;
} AXPBDPOP;

typedef struct _AXPBVE {
    u16 currentVolume;
    s16 currentDelta;
} AXPBVE;

typedef struct _AXPBFIR {
    u16 numCoefs, coefsHi, coefsLo;
} AXPBFIR;

typedef struct _AXPBADDR {
    u16 loopFlag, format;
    u16 loopAddressHi, loopAddressLo;
    u16 endAddressHi, endAddressLo;
    u16 currentAddressHi, currentAddressLo;
} AXPBADDR;

typedef struct _AXPBADPCM {
    u16 a[8][2];
    u16 gain, pred_scale, yn1, yn2;
} AXPBADPCM;

typedef struct _AXPBSRC {
    u16 ratioHi, ratioLo, currentAddressFrac;
    u16 last_samples[4];
} AXPBSRC;

typedef struct _AXPBADPCMLOOP {
    u16 loop_pred_scale, loop_yn1, loop_yn2;
} AXPBADPCMLOOP;

typedef struct _AXPB {
    /* 0x00 */ u16 nextHi, nextLo;
    /* 0x04 */ u16 currHi, currLo;
    /* 0x08 */ u16 srcSelect, coefSelect, mixerCtrl, state, type;
    /* 0x12 */ AXPBMIX mix;
    /* 0x36 */ AXPBITD itd;
    /* 0x44 */ AXPBUPDATE update;
    /* 0x52 */ AXPBDPOP dpop;
    /* 0x64 */ AXPBVE ve;
    /* 0x68 */ AXPBFIR fir;
    /* 0x6E */ AXPBADDR addr;
    /* 0x7E */ AXPBADPCM adpcm;
    /* 0xA6 */ AXPBSRC src;
    /* 0xB4 */ AXPBADPCMLOOP adpcmLoop;
    /* 0xBA */ u16 pad[25];
} AXPB;

typedef struct _AXPBITDBUFFER {
    s16 data[32];
} AXPBITDBUFFER;

typedef struct _AXVPB {
    /* 0x000 */ void* next;
    /* 0x004 */ void* prev;
    /* 0x008 */ void* next1;
    /* 0x00C */ u32 priority;
    /* 0x010 */ void (*callback)(void*);
    /* 0x014 */ u32 userContext;
    /* 0x018 */ u32 index;
    /* 0x01C */ u32 sync;
    /* 0x020 */ u32 depop;
    /* 0x024 */ u32 updateMS;
    /* 0x028 */ u32 updateCounter;
    /* 0x02C */ u32 updateTotal;
    /* 0x030 */ u16* updateWrite;
    /* 0x034 */ u16 updateData[128];
    /* 0x134 */ void* itdBuffer;
    /* 0x138 */ AXPB pb;
} AXVPB;

typedef struct _AXSPB {
    u16 dpopLHi, dpopLLo;
    s16 dpopLDelta;
    u16 dpopRHi, dpopRLo;
    s16 dpopRDelta;
    u16 dpopSHi, dpopSLo;
    s16 dpopSDelta;
    u16 dpopALHi, dpopALLo;
    s16 dpopALDelta;
    u16 dpopARHi, dpopARLo;
    s16 dpopARDelta;
    u16 dpopASHi, dpopASLo;
    s16 dpopASDelta;
    u16 dpopBLHi, dpopBLLo;
    s16 dpopBLDelta;
    u16 dpopBRHi, dpopBRLo;
    s16 dpopBRDelta;
    u16 dpopBSHi, dpopBSLo;
    s16 dpopBSDelta;
} AXSPB;

typedef struct _AXPROFILE {
    s64 axFrameStart, auxProcessingStart, auxProcessingEnd;
    s64 userCallbackStart, userCallbackEnd, axFrameEnd;
    u32 axNumVoices;
} AXPROFILE;

typedef struct _AX_AUX_DATA {
    s32* l;
    s32* r;
    s32* s;
} AX_AUX_DATA;

typedef struct _AX_AUX_DATA_DPL2 {
    s32* l;
    s32* r;
    s32* ls;
    s32* rs;
} AX_AUX_DATA_DPL2;

typedef void (*AXCallback)(void);
typedef void (*AXAuxCallback)(void* data, void* context);

void AXFreeVoice(AXVPB* p);
AXVPB* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext);
void AXSetVoicePriority(AXVPB* p, u32 priority);

#define AX_MAX_VOICES 64
#define AX_PRIORITY_STACKS 32
#define AX_DSP_SLAVE_LENGTH 0xF90

#endif
