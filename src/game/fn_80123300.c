#include "game.h"

typedef struct MidiEvent {
    u8 pad0[0x54];
    u8 status;
    u8 type;
    u8 data;
    u8 pad57[2];
    u8 channel;
} MidiEvent;

typedef struct Track {
    u8 pad0[0x3174];
    u8 *cursor;
    u8 *loop;
    u8 pad317C[0x319A - 0x317C];
    u8 flags319A[0x10];
    s8 value31AA[0x10];
    u8 pad31BA[0x10];
    s8 value31CA[0x10];
    s8 value31DA[0x10];
    s8 value31EA[0x10];
    u8 pad31FA[0x40];
    s8 value323A[0x10];
    s8 value324A[0x10];
    s8 value325A[0x10];
    s8 value326A[0x10];
} Track;

void OSPanic();
void OSReport();
void fn_801234CC(MidiEvent *, Track *);
void fn_801238A0(MidiEvent *, Track *);
extern u8 lbl_80205418[];
extern u8 lbl_80205440[];
extern u8 lbl_80205460[];

/* Handles a controller event: records the value for its channel and passes the event on to the synthesizer. 0x06 and
   0x26 go to fn_801234CC instead of being recorded here. 0x66 to 0x69 are not passed on; 0x66 marks the loop start and
   0x67 jumps back to it. */
void fn_80123300(MidiEvent *event, Track *track)
{
    s8 value;

    track->cursor += 3;
    value = event->data;
    switch (event->type) {
    case 0x01:
        track->value323A[event->channel] = value;
        break;
    case 0x06:
    case 0x26:
        fn_801234CC(event, track);
        break;
    case 0x07:
        track->value31CA[event->channel] = value;
        break;
    case 0x0A:
        track->value31EA[event->channel] = value;
        break;
    case 0x0B:
        track->value31DA[event->channel] = value;
        break;
    case 0x40:
        track->value324A[event->channel] = value;
        break;
    case 0x5B:
        track->value325A[event->channel] = value;
        break;
    case 0x5C:
        track->value326A[event->channel] = value;
        break;
    case 0x66:
        track->loop = track->cursor;
        return;
    case 0x67:
        track->cursor = track->loop;
        return;
    case 0x68:
        track->value31AA[event->channel] = value;
        return;
    case 0x69:
        track->flags319A[event->channel] |= 1;
        return;
    default:
        OSReport(lbl_80205418, event->status, event->type, event->data);
        OSPanic(lbl_80205440, 0xC4, lbl_80205460);
        break;
    }
    fn_801238A0(event, track);
}
