#include "game.h"

typedef struct MidiMessage {
    u8 status;
    u8 control;
    u8 value;
    u8 pad;
} MidiMessage;

typedef struct Sequencer {
    u8 pad0[0x24];
    u8 synth[0x3188 - 0x24];
    s8 pending;
    u8 kinds[4];
    u8 values[5];
    u16 masks[28];
    u8 volume[32];
    u8 pan[16];
} Sequencer;

void SYNMidiInput(void *synth, MidiMessage *message);

void fn_80122C4C(Sequencer *seq)
{
    MidiMessage msg;
    s32 i;
    u16 mask;
    u16 channel;

    if (seq->pending == 0) {
        return;
    }
    for (i = 0; i < seq->pending; i++) {
        mask = seq->masks[i];
        if (seq->kinds[i] == 8) {
            msg.control = 7;
        } else {
            msg.control = 10;
        }
        msg.value = seq->values[i];
        for (channel = 0; channel <= 15; channel++) {
            if (mask & 1) {
                if (msg.control == 7) {
                    seq->volume[channel] = msg.value;
                } else {
                    seq->pan[channel] = msg.value;
                }
                msg.status = 0xB0 | channel;
                SYNMidiInput(seq->synth, &msg);
            }
            mask >>= 1;
        }
    }
    seq->pending = 0;
}
