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

typedef struct VoiceGroup VoiceGroup;

typedef struct VoiceOwner {
    u8 pad0[4];
    s32 id;
    u8 unk8;
    u8 pad9[0x3163];
    VoiceGroup *group;
} VoiceOwner;

Voice *fn_801263E4(VoiceGroup *group, s32 priority);

/* Gets a voice from the owner's group (fn_801263E4), sets it up as kind 2 and returns it. Returns NULL if the group
   gave none. */
Voice *fn_80126350(VoiceOwner *owner, s32 priority) {
    Voice *voice = fn_801263E4(owner->group, priority);

    if (voice == NULL) {
        return NULL;
    }
    voice->owner = owner->id;
    if (owner->unk8 == 1) {
        voice->unk9 = 2;
    } else {
        voice->unk9 = 1;
    }
    voice->kind = 2;
    voice->unk8 = 0;
    voice->unkC = 0;
    voice->unk18 = -1;
    voice->unk14 = NULL;
    voice->unk1A = -1;
    voice->flags0 = 1;
    return voice;
}
