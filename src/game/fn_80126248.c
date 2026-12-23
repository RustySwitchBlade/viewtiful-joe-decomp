#include "game.h"

typedef struct Voice {
    u16 flags0;
    u16 index;
    s32 owner;
    u8 unk8;
    u8 unk9;
    u8 kind;
    u8 padB;
    u32 unkC;
    s32 unk10;
    void *unk14;
    s16 unk18;
    s16 unk1A;
    s8 priority;
    s8 unk1D;
    s8 unk1E;
    s8 unk1F;
} Voice;

typedef struct Sequence {
    u8 pad0[0x24];
    u8 synth[0x3258];
} Sequence;

extern Sequence lbl_802DE2F4[4];

void fn_80121E50(void *, s32);
void fn_801238E8(void *synth, u8 status, u8 first, u8 second);

/* Stops a voice. Kind 2: sends MIDI status 0x90 with data bytes unk1F and 0 (a note-on with velocity 0) to the synth
   of its sequence and frees the voice. Other kinds: passes unk14 and unk10 to fn_80121E50. */
void fn_80126248(Voice *voice) {
    if (voice->kind == 2) {
        Sequence *sequence = &lbl_802DE2F4[voice->unk1D];

        fn_801238E8(sequence->synth, voice->unk1E | 0x90, voice->unk1F, 0);
        voice->flags0 = 0;
        voice->unk14 = NULL;
    } else {
        fn_80121E50(voice->unk14, voice->unk10);
    }
}
