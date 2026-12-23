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
    u8 pad0[0x24];
    u8 synth[0x321A - 0x24];
    s8 value321A[0x10];
    s8 value322A[0x10];
} Track;

typedef struct MidiMessage {
    u8 status;
    u8 control;
    u8 value;
    u8 pad;
} MidiMessage;

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void SYNMidiInput(void *synth, MidiMessage *message);

/* Sends controllers 0x64 and 0x65 with value 0 to the synthesizer, then records the event's data for its channel. */
void fn_801234CC(MidiEvent *event, Track *track)
{
    MidiMessage message;
    s32 enabled;

    message.status = event->channel | 0xB0;
    message.control = 0x64;
    message.value = 0;
    enabled = OSDisableInterrupts();
    SYNMidiInput(track->synth, &message);
    OSRestoreInterrupts(enabled);

    message.status = event->channel | 0xB0;
    message.control = 0x65;
    message.value = 0;
    enabled = OSDisableInterrupts();
    SYNMidiInput(track->synth, &message);
    OSRestoreInterrupts(enabled);

    if (event->type == 6) {
        track->value321A[event->channel] = event->data;
    } else {
        track->value322A[event->channel] = event->data;
    }
}
