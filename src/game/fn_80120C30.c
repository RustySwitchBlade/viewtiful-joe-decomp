#include "game.h"

typedef struct Voice {
    u16 active;
    u8 pad2[8];
    u8 kind;
    u8 padB[5];
    s32 time10;
    void *sound;
    u8 pad18[8];
} Voice;

typedef struct SoundState {
    u8 pad0[0x2A];
    s16 maxTime2A;
} SoundState;

extern Voice lbl_802DB7B4[64];

void fn_80121E50(void *, s32);

/* Passes the sound of every voice of kind 1 in use to fn_80121E50 with the voice's time; mode 1 limits the
   time to the state's maximum. */
void fn_80120C30(SoundState *state, s32 mode) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Voice *voice = &lbl_802DB7B4[i];
        if (voice->active != 0 && voice->kind == 1) {
            s32 time = voice->time10;
            if (mode == 1 && state->maxTime2A < time) {
                time = state->maxTime2A;
            }
            fn_80121E50(voice->sound, time);
        }
    }
}
