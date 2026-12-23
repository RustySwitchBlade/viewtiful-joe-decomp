#include "game.h"

typedef struct SoundGlobals {
    u8 pad0[0x60];
    u32 maxCycles;
    u32 peakCycles;
    u32 cycles;
    u16 peak6C;
    u16 count6E;
    u16 peak70;
    u16 count72;
    u16 peak74;
    u16 count76;
    u16 peak78;
    u16 count7A;
    u16 peak7C;
    u16 count7E;
} SoundGlobals;

typedef struct SoundWork {
    u16 flags0;
    u8 pad2[0x1E];
} SoundWork;

typedef struct SoundVoice {
    u16 flags0;
    u8 pad2[0x7A];
} SoundVoice;

typedef struct SoundStream {
    u8 pad0[0xC8];
    void *voices[2];
    u8 padD0[0x7C];
} SoundStream;

typedef struct SoundSequence {
    u8 pad0[0x24];
    u8 synth[0x3140];
    s32 active3164;
    u8 pad3168[0x114];
} SoundSequence;

extern SoundGlobals lbl_802D95C0;
extern SoundWork lbl_802DB7B4[64];
extern SoundVoice lbl_802DBFB4[64];
extern SoundStream lbl_802EACE4[4];
extern SoundSequence lbl_802DE2F4[4];

u32 AXGetMaxDspCycles(void);
u32 AXGetDspCycles(void);
u32 SYNGetActiveNotes(void *synth);

/* Counts the sound resources in use and keeps the highest count of each. */
void fn_8012282C(void)
{
    SoundGlobals *sound = &lbl_802D95C0;
    SoundSequence *sequence;
    s32 i;

    sound->maxCycles = AXGetMaxDspCycles();
    sound->cycles = AXGetDspCycles();
    if (sound->cycles >= sound->peakCycles) {
        sound->peakCycles = sound->cycles;
    }

    sound->count6E = 0;
    for (i = 0; i < 64; i++) {
        if (lbl_802DB7B4[i].flags0 != 0) {
            sound->count6E++;
        }
    }
    if (sound->count6E >= sound->peak6C) {
        sound->peak6C = sound->count6E;
    }

    sound->count72 = 0;
    for (i = 0; i < 64; i++) {
        if (lbl_802DBFB4[i].flags0 != 0) {
            sound->count72++;
        }
    }
    if (sound->count72 >= sound->peak70) {
        sound->peak70 = sound->count72;
    }

    sound->count76 = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_802EACE4[i].voices[0] != NULL) {
            sound->count76++;
        }
        if (lbl_802EACE4[i].voices[1] != NULL) {
            sound->count76++;
        }
    }
    if (sound->count76 >= sound->peak74) {
        sound->peak74 = sound->count76;
    }

    sound->count7A = 0;
    for (i = 0; i < 4; i++) {
        sequence = &lbl_802DE2F4[i];
        if (sequence->active3164 != 0) {
            sound->count7A += SYNGetActiveNotes(sequence->synth);
        }
    }
    if (sound->count7A >= sound->peak78) {
        sound->peak78 = sound->count7A;
    }

    sound->count7E = sound->count72 + sound->count76 + sound->count7A;
    if (sound->count7E >= sound->peak7C) {
        sound->peak7C = sound->count7E;
    }
}
