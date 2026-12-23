#include "game.h"

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[0x7A];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];
extern const char lbl_80205398[];

void OSReport(const char *format, ...);

/* Returns the first voice that is not in use, or NULL. */
SoundVoice *fn_80121CEC(void)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        if (lbl_802DBFB4[i].flags0 == 0) {
            return &lbl_802DBFB4[i];
        }
    }
    OSReport(lbl_80205398);
    return NULL;
}
