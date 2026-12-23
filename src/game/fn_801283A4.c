#include "game.h"

typedef struct Voice {
    u16 active;
    u8 pad2[8];
    u8 kind;
    u8 padB[0x13];
    s8 track;
    u8 pad1F;
} Voice;

typedef struct Sequence {
    u8 pad0[0x319A];
    u8 flags[16];
    s8 priority[16];
    s8 program[16];
    s8 volume[16];
    s8 expression[16];
    s8 pan[16];
    u8 pitchM[16];
    u8 pitchL[16];
    s8 pitchSenseM[16];
    s8 pitchSenseL[16];
    s8 modulation[16];
    s8 hold[16];
    s8 auxA[16];
    s8 auxB[16];
} Sequence;

typedef struct Menu {
    u8 pad0[0x10];
    s32 value10;
} Menu;

extern Menu lbl_8030B220;
extern Sequence lbl_802DE2F4;
extern Voice lbl_802DB7B4[64];

Sequence *fn_80123764(s32);
void fn_80127B5C(void *);
void fn_800C2610();
void fn_800C26B8();

/* Prints a table of the 16 tracks of a sequence: one column a track, one row a value. The fields of
   Sequence, apart from flags, are named after the row titles. */
void fn_801283A4(void) {
    Sequence *seq;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 notes;

    seq = fn_80123764(lbl_8030B220.value10);
    if (seq == NULL) seq = &lbl_802DE2F4;

    fn_800C2610(0x18, 0x54, 0, 1, "TRACK    :");
    fn_800C2610(0x18, 0x62, 0, 1, "NOTE ON  :");
    fn_800C2610(0x18, 0x70, 0, 1, "PRIO     :");
    fn_800C2610(0x18, 0x7E, 0, 1, "PROG NO  :");
    fn_800C2610(0x18, 0x8C, 0, 1, "CH_VOL   :");
    fn_800C2610(0x18, 0x9A, 0, 1, "EXPRESS  :");
    fn_800C2610(0x18, 0xA8, 0, 1, "PAN      :");
    fn_800C2610(0x18, 0xB6, 0, 1, "PITCH M  :");
    fn_800C2610(0x18, 0xC4, 0, 1, "PITCH L  :");
    fn_800C2610(0x18, 0xD2, 0, 1, "P SEN M  :");
    fn_800C2610(0x18, 0xE0, 0, 1, "P SEN L  :");
    fn_800C2610(0x18, 0xEE, 0, 1, "MODULATE :");
    fn_800C2610(0x18, 0xFC, 0, 1, "HOLD     :");
    fn_800C2610(0x18, 0x10A, 0, 1, "AUX A    :");
    fn_800C2610(0x18, 0x118, 0, 1, "AUX B    :");

    y = 0x54;
    for (i = 0; i < 16; i++) {
        x = i * 0x18 + 0x70;
        fn_800C26B8(6, 0xD, x, y, 0, 1, "%03d", i + 1);
        if (seq->flags[i] & 1) fn_800C26B8(6, 0xD, x, y, 4, 1, "D");
        notes = 0;
        for (j = 0; j < 64; j++) {
            Voice *voice = &lbl_802DB7B4[j];
            if (voice->active != 0 && voice->kind == 2 && voice->track == i) notes++;
        }
        fn_800C26B8(6, 0xD, x, y + 0xE, 0, 1, "%3d", notes);
        fn_800C26B8(6, 0xD, x, y + 0x1C, 0, 1, "%3d", seq->priority[i]);
        fn_800C26B8(6, 0xD, x, y + 0x2A, 0, 1, "%3d", seq->program[i] + 1);
        fn_800C26B8(6, 0xD, x, y + 0x38, 0, 1, "%3d", seq->volume[i]);
        fn_800C26B8(6, 0xD, x, y + 0x46, 0, 1, "%3d", seq->expression[i]);
        fn_800C26B8(6, 0xD, x, y + 0x54, 0, 1, "%3d", seq->pan[i]);
        fn_800C26B8(6, 0xD, x, y + 0x62, 0, 1, "%3d", seq->pitchM[i]);
        fn_800C26B8(6, 0xD, x, y + 0x70, 0, 1, "%3d", seq->pitchL[i]);
        fn_800C26B8(6, 0xD, x, y + 0x7E, 0, 1, "%3d", seq->pitchSenseM[i]);
        fn_800C26B8(6, 0xD, x, y + 0x8C, 0, 1, "%3d", seq->pitchSenseL[i]);
        fn_800C26B8(6, 0xD, x, y + 0x9A, 0, 1, "%3d", seq->modulation[i]);
        fn_800C26B8(6, 0xD, x, y + 0xA8, 0, 1, "%3d", seq->hold[i]);
        fn_800C26B8(6, 0xD, x, y + 0xB6, 0, 1, "%3d", seq->auxA[i]);
        fn_800C26B8(6, 0xD, x, y + 0xC4, 0, 1, "%3d", seq->auxB[i]);
    }
    fn_80127B5C(seq);
}
