#include "game.h"

/* The part of the audio library's AXVPB that is read here. */
typedef struct AxVoice {
    u8 pad0[0x146];
    u16 state;
    u8 pad148[0x1A6 - 0x148];
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
} AxVoice;

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[8];
    u16 flagsA;
    u16 flagsC;
    u8 padE[2];
    AxVoice *axVoice;
    u16 *owner;
    u8 pad18[0x64];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];

/* What is left to play, in the units of the voice's addresses. The current address is read first: that gives the
   original order of the two loads. */
static inline u32 remaining(AxVoice *ax) {
    u32 current = *(u32 *)&ax->currentAddressHi;
    u32 end = *(u32 *)&ax->endAddressHi;

    return end - current;
}

/* Sets bit 8 of every running voice, and bit 2 of its owner, unless bit 4 or its flagsC bit 1 is set or it does
   not loop and has at most 0x320 left to play. The argument is not used. */
void fn_80120CBC(void *state) {
    s32 i;

    for (i = 0; i < 64; i++) {
        SoundVoice *voice = &lbl_802DBFB4[i];
        if (voice->flags0 != 0 && !(voice->flags0 & 4) && !(voice->flagsC & 1)) {
            AxVoice *ax = voice->axVoice;
            if (ax->state != 0
                && (ax->loopFlag != 0 || remaining(ax) > 0x320)) {
                voice->flags0 |= 8;
                voice->flagsA |= 0x20;
                if (voice->owner != NULL) {
                    *voice->owner |= 2;
                }
            }
        }
    }
}
