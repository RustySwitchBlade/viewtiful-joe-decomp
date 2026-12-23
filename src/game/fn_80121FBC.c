#include "game.h"

typedef struct SoundGlobals {
    u8 pad0[0x28];
    s16 value28;
} SoundGlobals;

typedef struct SoundVoice {
    u8 pad0[0x50];
    s16 value50;
    s16 value52;
    s16 value54;
    s16 value56;
} SoundVoice;

extern SoundGlobals lbl_802D95C0;

/* Multiplies two values of the voice, each in units of 127, by the same global value. */
void fn_80121FBC(SoundVoice *voice)
{
    SoundGlobals *sound = &lbl_802D95C0;

    voice->value54 = voice->value50 / 127 * sound->value28;
    voice->value56 = voice->value52 / 127 * sound->value28;
}
