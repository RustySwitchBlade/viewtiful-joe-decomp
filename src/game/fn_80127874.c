#include "game.h"

typedef struct SoundEntry {
    u16 patchNote; /* patch in the high byte, note in the low */
    s8 channel;
    s8 monopoly;
    s8 prioNo;
    s8 pan;
    s8 vol;
    s8 auxA;
    s8 auxB;
    s8 volFlag;
    s16 pitchL;
    s16 pitchH;
    u16 ext;
    u8 srdType;
    s8 span;
    s8 svol;
    u8 pad13[3];
    u16 flags;
} SoundEntry;

typedef struct Sequence {
    u16 beFlag;
    s16 workId;
    u8 pad4[0x316C];
    u32 topSeq;
    u32 nowSeq;
    u32 lopSeq;
    s32 tempo;
    s32 tpm;
    s32 dTime;
} Sequence;

typedef struct Menu {
    u8 pad0[0x10];
    s32 value10;
} Menu;

/* Defined in fn_8012733C.c, which prints them too. */
extern const char lbl_80205630[];
extern const char lbl_80205640[];
extern const char lbl_80205688[];
extern const char lbl_8020569C[];
extern const char lbl_802056E0[];
extern const char lbl_802056F0[];

extern Menu lbl_8030B220;
extern Sequence lbl_802DE2F4;

void fn_800C2610();
Sequence *fn_80123764(s32);
void fn_80127B5C(void *);

/* Prints the fields of a sound table entry that plays a sequence, and the state of the sequence shown in the menu.
   The fields of Sequence are named after the row titles. */
void fn_80127874(void *bank, SoundEntry *entry, s32 x, s32 y) {
    Sequence *seq;

    fn_800C2610(x, y, 0, 1, "MIDI_NO   : %5d", entry->patchNote >> 8);
    fn_800C2610(x, y + 0xE, 0, 1, lbl_802056E0, entry->volFlag);
    fn_800C2610(x, y + 0x1C, 0, 1, lbl_802056F0, entry->vol);
    fn_800C2610(x, y + 0x2A, 0, 1, lbl_80205630, entry->channel);
    fn_800C2610(x, y + 0x38, 0, 1, lbl_80205640, entry->monopoly);
    if (entry->flags & 0x4000) {
        fn_800C2610(x, y + 0x46, 0, 1, lbl_80205688);
    } else {
        fn_800C2610(x, y + 0x46, 0, 1, lbl_8020569C);
    }
    if (entry->flags & 0x100) {
        fn_800C2610(x, y + 0x54, 0, 1, "MIDI_TYPE :   BGM");
    } else {
        fn_800C2610(x, y + 0x54, 0, 1, "MIDI_TYPE :    SE");
    }

    seq = fn_80123764(lbl_8030B220.value10);
    if (seq == NULL) seq = &lbl_802DE2F4;
    fn_800C2610(0x18, y + 0x54, 0, 1, "BE_FLAG : %04X", seq->beFlag);
    fn_800C2610(0x18, y + 0x62, 0, 1, "WORK_ID : %04X", seq->workId);
    fn_800C2610(0x18, y + 0x7E, 0, 1, "TOP SEQ : %08X", seq->topSeq);
    fn_800C2610(0x18, y + 0x8C, 0, 1, "NOW SEQ : %08X", seq->nowSeq);
    fn_800C2610(0x18, y + 0x9A, 0, 1, "LOP SEQ : %08X", seq->lopSeq);
    fn_800C2610(0x18, y + 0xA8, 0, 1, "TEMPO   : %8d", seq->tempo);
    fn_800C2610(0x18, y + 0xB6, 0, 1, "TPM     : %8d", seq->tpm);
    fn_800C2610(0x18, y + 0xC4, 0, 1, "D TIME  : %8d", seq->dTime);
    fn_80127B5C(seq);
}
