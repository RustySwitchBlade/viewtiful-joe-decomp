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

typedef struct PatchRegion {
    u32 field0;
    s32 volume;
    u8 pad8[8];
    s32 sample;
    u32 field14;
} PatchRegion;

typedef struct PatchSample {
    u8 pad0[0x4C];
    s32 pan;
} PatchSample;

typedef struct PatchMap {
    u16 region[128];
} PatchMap;

typedef struct PatchBank {
    u32 field0;
    s32 mapOffset;
    s32 regionOffset;
    s32 sampleOffset;
} PatchBank;

typedef struct SoundBank {
    u8 pad0[8];
    PatchBank *patches;
} SoundBank;

/* Named because fn_80127C14 and fn_80127874 load some of these strings too. */
const char lbl_80205610[] __attribute__((section(".rodata"))) = "PATCH     : %5d";
const char lbl_80205620[] __attribute__((section(".rodata"))) = "NOTE      : %5d";
const char lbl_80205630[] __attribute__((section(".rodata"))) = "CH_NO     : %5d";
const char lbl_80205640[] __attribute__((section(".rodata"))) = "MONOPOLY  : %5d";
const char lbl_80205650[] __attribute__((section(".rodata"))) = "LINK      :     1";
const char lbl_80205664[] __attribute__((section(".rodata"))) = "LINK      :     0";
const char lbl_80205678[] __attribute__((section(".rodata"))) = "PRIO_NO   : %5d";
const char lbl_80205688[] __attribute__((section(".rodata"))) = "PRIO_MODE :   BCK";
const char lbl_8020569C[] __attribute__((section(".rodata"))) = "PRIO_MODE :   FWD";
const char lbl_802056B0[] __attribute__((section(".rodata"))) = "AUX_A     : %5d";
const char lbl_802056C0[] __attribute__((section(".rodata"))) = "AUX_B     : %5d";
const char lbl_802056D0[] __attribute__((section(".rodata"))) = "PAN       : %5d";
const char lbl_802056E0[] __attribute__((section(".rodata"))) = "VOL_FLAG  : %5d";
const char lbl_802056F0[] __attribute__((section(".rodata"))) = "VOL       : %5d";
const char lbl_80205700[] __attribute__((section(".rodata"))) = "PITCH_L   : %5d";
const char lbl_80205710[] __attribute__((section(".rodata"))) = "PITCH_H   : %5d";
const char lbl_80205720[] __attribute__((section(".rodata"))) = "BLK(EXT)  : %5d";
const char lbl_80205730[] __attribute__((section(".rodata"))) = "REQ(EXT)  : %5d";
const char lbl_80205740[] __attribute__((section(".rodata"))) = "SRD_TYPE  :   OFF";
const char lbl_80205754[] __attribute__((section(".rodata"))) = "SRD_TYPE  :   DIR";
const char lbl_80205768[] __attribute__((section(".rodata"))) = "SRD_TYPE  :  UPDT";
const char lbl_8020577C[] __attribute__((section(".rodata"))) = "SRD_TYPE  :  ONCE";
const char lbl_80205790[] __attribute__((section(".rodata"))) = "SPAN      : %5d";
const char lbl_802057A0[] __attribute__((section(".rodata"))) = "SVOL      : %5d";
const char lbl_802057B0[] __attribute__((section(".rodata"))) = "VOL(DLS)  : %5d";
const char lbl_802057C0[] __attribute__((section(".rodata"))) = "VOL(SYN)  : %5d";
const char lbl_802057D0[] __attribute__((section(".rodata"))) = "VOL(AX)   : %5d";
const char lbl_802057E0[] __attribute__((section(".rodata"))) = "PAN(DLS)  : %5d";

void fn_800C2610();
s32 fn_80125F9C(s32);
s16 fn_80125FB0(s32);

/* Prints the fields of a sound table entry and of the bank region and sample its patch and note select. */
void fn_8012733C(SoundBank *bank, SoundEntry *entry, s32 x, s32 y) {
    PatchBank *patches = bank->patches;
    PatchMap *map;
    PatchRegion *region;
    PatchSample *sample;
    s32 dls;
    s32 syn;
    s32 ax;

    map = (PatchMap *)((u8 *)patches + patches->mapOffset);
    map += entry->patchNote >> 8;
    region = (PatchRegion *)((u8 *)patches + patches->regionOffset);
    region += map->region[entry->patchNote & 0xFF];
    sample = (PatchSample *)((u8 *)patches + patches->sampleOffset);
    sample += region->sample;

    fn_800C2610(x, y, 0, 1, lbl_80205610, entry->patchNote >> 8);
    fn_800C2610(x, y + 0xE, 0, 1, lbl_80205620, entry->patchNote & 0xFF);
    fn_800C2610(x, y + 0x1C, 0, 1, lbl_80205630, entry->channel);
    fn_800C2610(x, y + 0x2A, 0, 1, lbl_80205640, entry->monopoly);
    if (entry->flags & 0x2000) {
        fn_800C2610(x, y + 0x38, 0, 1, lbl_80205650);
    } else {
        fn_800C2610(x, y + 0x38, 0, 1, lbl_80205664);
    }
    fn_800C2610(x, y + 0x46, 0, 1, lbl_80205678, entry->prioNo);
    if (entry->flags & 0x4000) {
        fn_800C2610(x, y + 0x54, 0, 1, lbl_80205688);
    } else {
        fn_800C2610(x, y + 0x54, 0, 1, lbl_8020569C);
    }
    fn_800C2610(x, y + 0x62, 0, 1, lbl_802056B0, entry->auxA);
    fn_800C2610(x, y + 0x70, 0, 1, lbl_802056C0, entry->auxB);
    fn_800C2610(x, y + 0x7E, 0, 1, lbl_802056D0, entry->pan);
    fn_800C2610(x, y + 0x8C, 0, 1, lbl_802056E0, entry->volFlag);
    fn_800C2610(x, y + 0x9A, 0, 1, lbl_802056F0, entry->vol);
    fn_800C2610(x, y + 0xA8, 0, 1, lbl_80205700, entry->pitchL);
    fn_800C2610(x, y + 0xB6, 0, 1, lbl_80205710, entry->pitchH);
    x += 0xA8;
    fn_800C2610(x, y, 0, 1, lbl_80205720, entry->ext >> 12);
    fn_800C2610(x, y + 0xE, 0, 1, lbl_80205730, entry->ext & 0xFFF);
    if (entry->srdType == 0) {
        fn_800C2610(x, y + 0x1C, 0, 1, lbl_80205740);
    }
    if (entry->srdType == 1) {
        fn_800C2610(x, y + 0x1C, 0, 1, lbl_80205754);
    }
    if (entry->srdType == 2) {
        fn_800C2610(x, y + 0x1C, 0, 1, lbl_80205768);
    }
    if (entry->srdType == 3) {
        fn_800C2610(x, y + 0x1C, 0, 1, lbl_8020577C);
    }
    fn_800C2610(x, y + 0x2A, 0, 1, lbl_80205790, entry->span);
    fn_800C2610(x, y + 0x38, 0, 1, lbl_802057A0, entry->svol);
    dls = region->volume / 65536;
    syn = entry->vol < 0 ? fn_80125FB0(dls) : entry->vol;
    ax = fn_80125F9C(syn);
    fn_800C2610(0x18, y + 0x54, 0, 1, lbl_802057B0, dls);
    fn_800C2610(0x18, y + 0x62, 0, 1, lbl_802057C0, syn);
    fn_800C2610(0x18, y + 0x70, 0, 1, lbl_802057D0, ax);
    fn_800C2610(0x18, y + 0x8C, 0, 1, lbl_802057E0, sample->pan);
}
