#include "game.h"

typedef struct SoundMessage {
    u16 active;
    u8 pad2[2];
    u8 type;
    u8 pad5[0x23];
} SoundMessage;

typedef struct SoundState {
    u8 pad0[0x18];
    s32 writeQueue;
    s32 readQueue;
} SoundState;

extern SoundMessage lbl_802DA3B4[2][64];

void fn_80120F74(SoundMessage *message);
void fn_80121238(SoundMessage *message);

/* Handles and clears every message in the read queue, then swaps the two queues. */
void fn_80120ED4(SoundState *state)
{
    SoundMessage *message;
    s32 i;

    for (i = 0; i < 64; i++) {
        message = &lbl_802DA3B4[state->readQueue][i];
        if (message->active != 0) {
            if (message->type == 3) {
                fn_80120F74(message);
            } else {
                fn_80121238(message);
            }
            message->active = 0;
        }
    }
    state->writeQueue ^= 1;
    state->readQueue ^= 1;
}
