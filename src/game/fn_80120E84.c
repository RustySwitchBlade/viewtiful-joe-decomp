#include "game.h"

typedef struct SoundVoice {
    u16 flags;
    u8 pad2[8];
    u16 update;
    u8 padC[0x70];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];

/* Marks every voice in use without flag 4 for an update: bit 2 for kind 2, bit 1 for any other kind. */
void fn_80120E84(s32 unused, s32 kind)
{
    SoundVoice *voice;
    s32 i;

    for (i = 0; i < 64; i++) {
        voice = &lbl_802DBFB4[i];
        if (voice->flags != 0 && !(voice->flags & 4)) {
            if (kind == 2) {
                voice->update |= 2;
            } else {
                voice->update |= 1;
            }
        }
    }
}
