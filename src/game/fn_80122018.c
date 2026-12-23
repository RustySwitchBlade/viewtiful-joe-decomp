#include "game.h"

typedef struct SoundGlobals {
    u8 pad0[0x30];
    s16 value30;
    u8 pad32[2];
    s16 value34;
} SoundGlobals;

typedef struct SoundVoice {
    u8 pad0[0x40];
    s32 entry40;
    u8 pad44[0x14];
    s16 value58;
    s16 value5A;
    u8 pad5C[0xC];
    s16 fade68;
} SoundVoice;

extern SoundGlobals lbl_802D95C0;

s32 fn_80125F9C(s32);

/* Combines two global values with the voice's value and fade, and stores the product and its table entry. */
void fn_80122018(SoundVoice *voice)
{
    SoundGlobals *sound = &lbl_802D95C0;

    voice->value5A = sound->value30 / 127 * (sound->value34 >> 8);
    voice->value5A = voice->value5A / 127 * (voice->value58 >> 8);
    voice->value5A = voice->value5A / 127 * (voice->fade68 >> 8);
    voice->entry40 = fn_80125F9C(voice->value5A >> 8);
}
