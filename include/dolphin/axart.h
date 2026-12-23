/* The Dolphin SDK's AXART library: articulators (pan, pitch, volume, envelopes, LFOs, 3D
   placement) applied to AX voices through MIX (Mar 2003 build). Names follow the public
   SDK reconstruction doldecomp/dolsdk2004. */
#ifndef DOLPHIN_AXART_H
#define DOLPHIN_AXART_H

#include "dolphin/ax.h"

enum {
    AXART_TYPE_NONE,
    AXART_TYPE_3D,
    AXART_TYPE_PANNING,
    AXART_TYPE_ITD,
    AXART_TYPE_SRC,
    AXART_TYPE_PITCH,
    AXART_TYPE_PITCH_ENV,
    AXART_TYPE_PITCH_MOD,
    AXART_TYPE_VOLUME,
    AXART_TYPE_AUX_A_VOLUME,
    AXART_TYPE_AUX_B_VOLUME,
    AXART_TYPE_VOLUME_ENV,
    AXART_TYPE_AUX_A_VOLUME_ENV,
    AXART_TYPE_AUX_B_VOLUME_ENV,
    AXART_TYPE_VOLUME_MOD,
    AXART_TYPE_AUX_A_VOLUME_MOD,
    AXART_TYPE_AUX_B_VOLUME_MOD
};

typedef struct {
    void* next;
    u32 type;
} AXART_ART;

typedef struct {
    f32* lfo;
    u32 length;
    f32 delta;
    u32 sampleIndex;
    f32 counter;
    f32 sample1;
    f32 sample;
    f32 output;
} AXART_LFO;

typedef struct {
    /* 0x00 */ AXART_ART art;
    /* 0x08 */ f32 hAngle;
    /* 0x0C */ f32 vAngle;
    /* 0x10 */ f32 dist;
    /* 0x14 */ f32 closingSpeed;
    /* 0x18 */ u32 update;
    /* 0x1C */ u8 pan;
    /* 0x1D */ u8 span;
    /* 0x1E */ u8 src;
    /* 0x20 */ u16 itdL;
    /* 0x22 */ u16 itdR;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 attenuation;
} AXART_3D;

typedef struct {
    AXART_ART art;
    u8 pan;
    u8 span;
} AXART_PANNING;

typedef struct {
    AXART_ART art;
    u16 itdL;
    u16 itdR;
} AXART_ITD;

typedef struct {
    AXART_ART art;
    u8 src;
} AXART_SRC;

typedef struct {
    AXART_ART art;
    s32 cents;
} AXART_PITCH;

typedef struct {
    AXART_ART art;
    s32 delta;
    s32 target;
    s32 cents;
} AXART_PITCH_ENV;

typedef struct {
    AXART_ART art;
    AXART_LFO lfo;
    s32 cents;
} AXART_PITCH_MOD;

typedef struct {
    AXART_ART art;
    s32 attenuation;
} AXART_VOLUME, AXART_AUXA_VOLUME, AXART_AUXB_VOLUME;

typedef struct {
    AXART_ART art;
    s32 delta;
    s32 target;
    s32 attenuation;
} AXART_VOLUME_ENV, AXART_AUXA_VOLUME_ENV, AXART_AUXB_VOLUME_ENV;

typedef struct {
    AXART_ART art;
    AXART_LFO lfo;
    s32 attenuation;
} AXART_VOLUME_MOD, AXART_AUXA_VOLUME_MOD, AXART_AUXB_VOLUME_MOD;

typedef struct {
    /* 0x00 */ void* next;
    /* 0x04 */ void* prev;
    /* 0x08 */ AXVPB* axvpb;
    /* 0x0C */ f32 sampleRate;
    /* 0x10 */ AXART_ART* articulators;
} AXART_SOUND;

void AXARTInit(void);
void AXARTServiceSounds(void);
void AXARTAddSound(AXART_SOUND* sound);
void AXARTSet3DDistanceScale(f32 scale);
void AXARTSet3DDopplerScale(f32 scale);
void AXART3DSound(AXART_3D* articulator);
f32 AXARTCents(s32 cents);
void AXARTPitchEnv(AXART_PITCH_ENV* articulator);
void AXARTVolumeEnv(AXART_VOLUME_ENV* articulator);
void AXARTLfo(AXART_LFO* lfo);
void AXARTServiceSound(AXART_SOUND* sound);

void AXSetVoiceItdOn(AXVPB* p);
void AXSetVoiceSrcType(AXVPB* p, u32 type);
void AXSetVoiceSrcRatio(AXVPB* p, f32 ratio);
void AXSetVoiceItdTarget(AXVPB* p, u16 lShift, u16 rShift);

#endif
