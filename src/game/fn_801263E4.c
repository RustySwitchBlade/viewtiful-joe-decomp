#include "game.h"

typedef struct Voice {
    u16 flags0;
    u8 pad2[2];
    s32 owner;
    u8 pad8[2];
    u8 kind;
    u8 padB;
    u32 unkC;
    u8 pad10[0xC];
    s8 priority;
    u8 pad1D[3];
} Voice;

typedef struct VoiceGroup {
    u8 pad0[2];
    s8 first;
    s8 last;
    u8 pad4[0x12];
    u16 flags16;
} VoiceGroup;

extern Voice lbl_802DB7B4[];
void fn_80126248(Voice *);

/* Returns a free voice of the group. If there is none, takes the one with the lowest priority (the highest unkC among
   equals), passes it to fn_80126248 and returns it, but only if that priority is below the caller's (or equal, with
   the group's bit 0x4000 set), its kind is 2 or 1 as the group's bit 4 is set or clear, and its own bit 2 is clear. */
Voice *fn_801263E4(VoiceGroup *group, s32 priority) {
    s32 i;
    s32 lowest;
    Voice *best;
    u32 highest;
    Voice *voice;

    for (i = 0; i <= group->last; i++) {
        voice = &lbl_802DB7B4[group->first + i];
        if (voice->flags0 == 0) {
            return voice;
        }
    }
    lowest = 0x7F;
    for (i = 0; i <= group->last; i++) {
        if (lowest >= lbl_802DB7B4[group->first + i].priority) {
            lowest = lbl_802DB7B4[group->first + i].priority;
        }
    }
    if (lowest > priority || (lowest == priority && !(group->flags16 & 0x4000))) {
        return NULL;
    }
    best = NULL;
    highest = 0;
    for (i = 0; i <= group->last; i++) {
        voice = &lbl_802DB7B4[group->first + i];
        if (lowest == voice->priority && highest <= voice->unkC) {
            best = voice;
            highest = voice->unkC;
        }
    }
    if (best == NULL) {
        return NULL;
    }
    if (group->flags16 & 4) {
        if (best->kind != 2) {
            return NULL;
        }
    } else {
        if (best->kind != 1) {
            return NULL;
        }
    }
    if (best->flags0 & 2) {
        return NULL;
    }
    fn_80126248(best);
    return best;
}
