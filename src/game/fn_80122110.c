#include "game.h"

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[0x7A];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];

void fn_80122168(SoundVoice *);
void fn_8012221C(SoundVoice *);

/* Updates the fade and the mixer settings of every voice in use. */
void fn_80122110(void)
{
    SoundVoice *voice;
    s32 i;

    for (i = 0; i < 64; i++) {
        voice = &lbl_802DBFB4[i];
        if (voice->flags0 != 0) {
            fn_80122168(voice);
            fn_8012221C(voice);
        }
    }
}
