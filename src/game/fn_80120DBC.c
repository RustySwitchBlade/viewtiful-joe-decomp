#include "game.h"

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[8];
    u16 flagsA;
    u16 flagsC;
    u8 padE[0x6E];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];

void fn_80121FBC(SoundVoice *);

/* Marks every voice in use with bit 0x10, unless its bit 4 or its flagsC bit 2 is set, and passes it to
   fn_80121FBC. The argument is not used. */
void fn_80120DBC(void *state) {
    s32 i;

    for (i = 0; i < 64; i++) {
        SoundVoice *voice = &lbl_802DBFB4[i];
        if (voice->flags0 != 0 && !(voice->flags0 & 4) && !(voice->flagsC & 2)) {
            voice->flags0 |= 0x10;
            voice->flagsA |= 1;
            fn_80121FBC(voice);
        }
    }
}
