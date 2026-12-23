#include "game.h"

typedef struct SoundEntry {
    u16 active;
    u8 pad2[0x12];
    void *voice;
} SoundEntry;

typedef struct SoundVoice {
    u16 flags;
    u8 pad2[0xE];
    void *axVoice;
    SoundEntry *entry;
    u8 pad18[0x64];
} SoundVoice;

extern SoundVoice lbl_802DBFB4[64];

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enable);
void MIXReleaseChannel(void *axVoice);

/* Frees the voice that uses an AX voice, and the entry that refers to it. */
void fn_80121C04(void *axVoice)
{
    s32 enabled = OSDisableInterrupts();
    u32 i;

    for (i = 0; i < 64; i++) {
        SoundVoice *voice = &lbl_802DBFB4[i];
        SoundEntry *entry;

        if (axVoice == voice->axVoice) {
            MIXReleaseChannel(axVoice);
            entry = voice->entry;
            if (entry != NULL) {
                entry->active = 0;
                entry->voice = NULL;
            }
            voice->flags = 0;
            voice->entry = NULL;
            voice->axVoice = NULL;
            break;
        }
    }
    OSRestoreInterrupts(enabled);
}
