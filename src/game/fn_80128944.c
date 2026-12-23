#include "game.h"

/* The fields of these records are named after the row titles printed below. */
typedef struct WtRegion {
    u8 unityNote;
    u8 keyGroup;
    s16 fineTune;
    s32 attn;
    s32 loopStart;
    s32 loopLength;
    s32 artIndex;
    s32 sampleIndex;
} WtRegion;

typedef struct WtArt {
    u8 pad0[0x18];
    s32 attack;
    s32 decay;
    s32 sustain;
    s32 release;
    s32 vel2Attack;
    s32 key2Decay;
    u8 pad30[0x1C];
    s32 pan;
} WtArt;

typedef struct WtSample {
    u8 pad0[2];
    u16 sampleRate;
    u32 offset;
    u32 length;
    u16 adpcmIndex;
    u8 padE[2];
} WtSample;

typedef struct Archive Archive;

typedef struct Work {
    u8 pad0[0x744];
    WtRegion *region;
    WtArt *art;
    WtSample *sample;
} Work;

void fn_80128D38(Work *, Archive *, u16 *);
void fn_80128DEC(Work *);
void fn_800C2610();

/* Selects the records of a key with fn_80128D38 and prints three of them, one row a field. The
   sample's offset and length are printed converted (halved; 14 units of length count as 16) and, in
   parentheses, as stored. */
void fn_80128944(Work *w, Archive *arc, u16 *key) {
    u32 offset;
    u32 length;

    fn_80128D38(w, arc, key);

    fn_800C2610(0x18, 0xA8, 0, 1, "- WTREGION - ");
    fn_800C2610(0x18, 0xB6, 0, 1, "ART    IDX : %d", w->region->artIndex);
    fn_800C2610(0x18, 0xC4, 0, 1, "SAMPLE IDX : %d", w->region->sampleIndex);
    fn_800C2610(0x18, 0xD2, 0, 1, "unityNote  : %d", w->region->unityNote);
    fn_800C2610(0x18, 0xE0, 0, 1, "keyGroup   : %d", w->region->keyGroup);
    fn_800C2610(0x18, 0xEE, 0, 1, "fineTune   : %d", w->region->fineTune);
    fn_800C2610(0x18, 0xFC, 0, 1, "attn       : %08XH", w->region->attn);
    fn_800C2610(0x18, 0x10A, 0, 1, "             %d", w->region->attn >> 16);
    fn_800C2610(0x18, 0x118, 0, 1, "loopStart  : %08XH", w->region->loopStart);
    fn_800C2610(0x18, 0x126, 0, 1, "loopLength : %08XH", w->region->loopLength);

    fn_800C2610(0xB8, 0x54, 0, 1, "- WTART - ");
    fn_800C2610(0xB8, 0x62, 0, 1, "Attack     : %08XH", w->art->attack);
    fn_800C2610(0xB8, 0x70, 0, 1, "Decay      : %08XH", w->art->decay);
    fn_800C2610(0xB8, 0x7E, 0, 1, "Sustain    : %08XH", w->art->sustain);
    fn_800C2610(0xB8, 0x8C, 0, 1, "Release    : %08XH", w->art->release);
    fn_800C2610(0xB8, 0x9A, 0, 1, "Vel2Attack : %08XH", w->art->vel2Attack);
    fn_800C2610(0xB8, 0xA8, 0, 1, "Key2Decay  : %08XH", w->art->key2Decay);
    fn_800C2610(0xB8, 0xB6, 0, 1, "pan        : %08XH", w->art->pan);

    offset = w->sample->offset / 2;
    length = (w->sample->length / 14 * 16 + w->sample->length % 14) / 2;
    fn_800C2610(0xD8, 0xEE, 0, 1, "- WTSAMPLE - ");
    fn_800C2610(0xD8, 0xFC, 0, 1, "sampleRate : %d Hz", w->sample->sampleRate);
    fn_800C2610(0xD8, 0x10A, 0, 1, "offset     : %08XH (%08XH)", offset, w->sample->offset);
    fn_800C2610(0xD8, 0x118, 0, 1, "length     : %08XH (%08XH)", length, w->sample->length);
    fn_800C2610(0xD8, 0x126, 0, 1, "ADPCM IDX  : %d", w->sample->adpcmIndex);

    fn_80128DEC(w);
}
