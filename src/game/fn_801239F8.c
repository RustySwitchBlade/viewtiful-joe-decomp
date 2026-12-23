#include "game.h"

typedef struct SongHeader {
    u16 id;
    u8 pad2[4];
    u8 volume;
} SongHeader;

typedef struct SongBank {
    u8 pad0[8];
    u8 *wave;
    u8 *data;
    u32 aramBase;
} SongBank;

typedef struct SongParams {
    u8 pad0[4];
    u8 mode;
    u8 pad5[7];
    u32 owner;
    u8 pad10[0xD];
    u8 volume;
} SongParams;

typedef struct Track {
    u16 flags;
    u8 pad2[2];
    u32 owner;
    u8 mode;
    u8 pad9;
    u16 state;
    u8 padC[0xA];
    u16 volume;
    u8 pad18[0xC];
    u8 synth[0x3164 - 0x24];
    u32 aramBase;
    u8 *wave;
    SongHeader *header;
    u8 *start;
    u8 *cursor;
    u8 *loop;
    u8 pad317C[8];
    u32 delta;
} Track;

extern u32 lbl_802D95CC[];
Track *fn_80123AFC(void);
void fn_80123B60(Track *);
u32 fn_80123828(Track *);
void SYNInitSynth(void *synth, void *wavetable, u32 aramBase, u32 zeroBase, u32 priorityVoiceAlloc,
                  u32 priorityNoteOn, u32 priorityNoteRelease);

void fn_801239F8(SongBank *bank, SongHeader *header, SongParams *params)
{
    Track *track;
    u8 *data;

    track = fn_80123AFC();
    if (track != NULL) {
        track->flags = 0x11;
        track->owner = params->owner;
        fn_80123B60(track);
        if (params->mode == 2) {
            track->mode = 1;
        } else {
            track->mode = 2;
        }
        track->aramBase = bank->aramBase;
        track->wave = bank->wave;
        track->header = header;
        SYNInitSynth(track->synth, track->wave, track->aramBase, lbl_802D95CC[0], 30, 30, 1);
        data = bank->data;
        data += ((u32 *)(data + (header->id >> 8) * 4))[1];
        track->start = data;
        track->cursor = data;
        track->loop = data;
        track->delta = fn_80123828(track);
        if (params->volume & 0x80) {
            track->volume = header->volume << 8;
        } else {
            track->volume = params->volume << 8;
        }
        track->state |= 1;
        track->flags |= 0x10;
    }
}
