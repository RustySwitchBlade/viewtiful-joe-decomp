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

typedef struct VoiceOwner {
    u8 pad0[4];
    s32 id;
    u8 flags8;
} VoiceOwner;

extern Voice lbl_802DB7B4[64];

/* Sets up the voice at the given index as kind 3 for the owner and returns it, or returns NULL if it is in use. */
Voice *fn_801262CC(VoiceOwner *owner, s32 index) {
    Voice *voice = &lbl_802DB7B4[index];

    if (voice->flags0 != 0) {
        return NULL;
    }
    voice->owner = owner->id;
    if (owner->flags8 & 1) {
        voice->unk9 = 2;
    } else {
        voice->unk9 = 1;
    }
    voice->kind = 3;
    voice->unk8 = 0;
    voice->unkC = 0;
    voice->unk18 = -1;
    voice->unk14 = NULL;
    voice->unk1A = -1;
    voice->priority = 0x7F;
    voice->flags0 = 1;
    return voice;
}
