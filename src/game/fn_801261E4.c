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

extern Voice lbl_802DB7B4[64];

/* Clears the 64 voices, numbers them and sets their last three bytes to -1. */
void fn_801261E4(void) {
    u32 i;

    for (i = 0; i < 64; i++) {
        Voice *voice = &lbl_802DB7B4[i];
        u8 *p = (u8 *)voice;
        u32 j;

        for (j = 0; j < sizeof(Voice); j++) {
            *p++ = 0;
        }
        voice->index = i;
        voice->unk9 = 0;
        voice->kind = 0;
        voice->unk8 = 0;
        voice->unk1D = -1;
        voice->unk1E = -1;
        voice->unk1F = -1;
    }
}
