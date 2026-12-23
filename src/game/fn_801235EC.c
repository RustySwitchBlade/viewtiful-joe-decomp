#include "game.h"

void OSPanic();
void OSReport();
void fn_80123828(void *);
extern u8 lbl_80205440[];
extern u8 lbl_80205470[];
extern u8 lbl_80205494[];

typedef struct MidiEvent {
    u8 pad0[0x54];
    u8 status;
    u8 type;
    u8 data;
} MidiEvent;

typedef struct Track {
    u16 flags;
    u8 pad2[8];
    u16 wait;
    u8 padC[0x3174 - 0xC];
    u8 *cursor;
    u8 pad3178[4];
    s32 tempo;
} Track;

void fn_801235EC(MidiEvent *event, Track *track)
{
    s32 tempo;

    switch (event->type) {
    case 0x2F:
        track->wait = 0;
        track->flags &= 0xFFEF;
        break;
    case 0x51:
        track->cursor += 2;
        fn_80123828(track);
        tempo = *track->cursor++;
        tempo = (tempo << 8) | *track->cursor++;
        tempo = (tempo << 8) | *track->cursor++;
        track->tempo = tempo / 1000;
        break;
    default:
        OSReport(lbl_80205470, event->status, event->type, event->data);
        OSPanic(lbl_80205440, 0x120, lbl_80205494);
        break;
    }
}
