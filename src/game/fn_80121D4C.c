#include "game.h"

typedef struct SoundWork {
    u16 flags0;
    u8 pad2[0xA];
    s32 countC;
    u8 pad10[0x10];
} SoundWork;

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[0x7A];
} SoundVoice;

extern SoundWork lbl_802DB7B4[64];
extern SoundVoice lbl_802DBFB4[64];

void fn_80121DE0(SoundVoice *);

/* Runs fn_80121DE0 on every voice in use and advances the counters of the work entries in use. */
void fn_80121D4C(void)
{
    SoundWork *work;
    SoundVoice *voice;
    s32 i;

    for (i = 0; i < 64; i++) {
        voice = &lbl_802DBFB4[i];
        if (voice->flags0 != 0) {
            fn_80121DE0(voice);
        }
    }
    for (i = 0; i < 64; i++) {
        work = &lbl_802DB7B4[i];
        if (work->flags0 != 0 && work->countC != -1) {
            work->countC++;
        }
    }
}
